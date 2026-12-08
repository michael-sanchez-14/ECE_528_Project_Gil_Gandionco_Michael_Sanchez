
#include "msp.h"
#include <stdint.h>
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/SysTick_Interrupt.h"
#include "inc/Reflectance_Sensor.h"

#define PWM_NOMINAL             2500
#define MIN_TURN_MS             100
#define MAX_TURN_MS             1200
#define CENTER                  0x18

typedef enum
{
    MOVE_FORWARD,
    TURN_LEFT,
    WAIT_AT_FIRST_INTERSECTION,
    STOP
} Robot_State;

static volatile uint32_t Timer_A1_ms_elapsed = 0;

static Robot_State robot_state = MOVE_FORWARD;

static uint8_t intersection_count = 0;
static uint8_t intersection_active = 0;

static uint32_t stop_start_ms = 0;
static uint32_t stop_delay_ms = 2000;

static uint32_t turn_start_ms = 0;

static uint8_t turn_left_phase = 0;
static uint8_t center_clear_count = 0;


void Stage_Inputs_Init(void)
{
    P4->SEL0 &= ~0x1F;
    P4->SEL1 &= ~0x1F;
    P4->DIR &= ~0x1F;
    P4->REN |= 0x1F;
    P4->OUT &= ~0x1F;
}

void Update_Stage_LED(void)
{
    uint8_t inputs = P4->IN;
    uint8_t stage = inputs & 0x1E;

    switch (stage)
    {
        case 0x02:
            LED2_Output(RGB_LED_RED);
            break;

        case 0x04:
            LED2_Output(RGB_LED_GREEN);
            break;

        case 0x08:
            LED2_Output(RGB_LED_YELLOW);
            break;

        case 0x10:
            LED2_Output(RGB_LED_BLUE);
            break;

        default:
            LED2_Output(0);
            break;
    }
}


uint8_t Should_Turn_Left(void)
{
    uint8_t inputs = P4->IN;
    uint8_t carNum = inputs & 0x01;
    uint8_t stage = inputs & 0x1E;
    if (carNum)
    {
        return (stage == 0x10);
    }
    else
    {
        return (stage == 0x04 || stage == 0x10);
    }
}

void Follow_Line(int32_t Position)
{
    if (Position <= -47 && Position > -332)
    {
        Motor_Forward(PWM_NOMINAL - 1000, PWM_NOMINAL);
    }
    else if (Position >= 47 && Position < 332)
    {
        Motor_Forward(PWM_NOMINAL, PWM_NOMINAL - 1000);
    }
    else
    {
        Motor_Forward(PWM_NOMINAL, PWM_NOMINAL);
    }
}

void Handle_Left_Turn(uint8_t sensor)
{
    uint32_t elapsed = Timer_A1_ms_elapsed - turn_start_ms;
    Motor_Left(PWM_NOMINAL, PWM_NOMINAL);
    if (turn_left_phase == 0)
    {
        if (sensor != 0xFF)
        {
            turn_left_phase = 1;
            center_clear_count = 0;
        }
        return;
    }

    if (turn_left_phase == 1)
    {
        if ((sensor & CENTER) == 0)
        {
            center_clear_count++;
            if (center_clear_count >= 3)
            {
                turn_left_phase = 2;
            }
        }
        else
        {
            center_clear_count = 0;
        }

        return;
    }

    if (turn_left_phase == 2)
    {
        if (elapsed >= MIN_TURN_MS)
        {
            if ((sensor & CENTER) != 0)
            {
                robot_state = MOVE_FORWARD;
                turn_left_phase = 0;
                center_clear_count = 0;

                return;
            }
        }
    }

    if (elapsed >= MAX_TURN_MS)
    {
        robot_state = MOVE_FORWARD;
        turn_left_phase = 0;
        center_clear_count = 0;

        return;
    }
}

void Update_Robot_FSM(uint8_t sensor, int32_t Position)
{
    if (sensor == 0xFF)
    {
        if (!intersection_active)
        {
            intersection_active = 1;
            intersection_count++;
            if (intersection_count == 1)
            {
                robot_state = WAIT_AT_FIRST_INTERSECTION;
                stop_start_ms = Timer_A1_ms_elapsed;
                if ((P4->IN & 0x01) == 0)
                {
                    stop_delay_ms = 2500;
                }
                else
                {
                    stop_delay_ms = 2000;
                }
                Motor_Stop();
            }
            else if (intersection_count == 2)
            {
                robot_state = MOVE_FORWARD;
            }
            else if (intersection_count == 3)
            {
                if (Should_Turn_Left())
                {
                    robot_state = TURN_LEFT;
                    turn_left_phase = 0;
                    center_clear_count = 0;
                    turn_start_ms = Timer_A1_ms_elapsed;
                }
                else
                {
                    robot_state = MOVE_FORWARD;
                }
            }
            else
            {
                robot_state = MOVE_FORWARD;
            }
        }
    }
    else
    {
        intersection_active = 0;
    }
    switch (robot_state)
    {
        case MOVE_FORWARD:
            Follow_Line(Position);
            break;
        case WAIT_AT_FIRST_INTERSECTION:
        {
            uint32_t elapsed = Timer_A1_ms_elapsed - stop_start_ms;
            Motor_Stop();
            if (elapsed >= stop_delay_ms)
            {
                robot_state = MOVE_FORWARD;
            }
            break;
        }
        case TURN_LEFT:
            Handle_Left_Turn(sensor);
            break;
        case STOP:
            Motor_Stop();
            break;
        default:
            Motor_Stop();
            break;
    }
}

void Timer_A1_Periodic_Task(void)
{
    Timer_A1_ms_elapsed++;
    if ((Timer_A1_ms_elapsed % 10) == 0)
    {
        Reflectance_Sensor_Start();
    }
    if ((Timer_A1_ms_elapsed % 10) == 1)
    {
        uint8_t sensor = Reflectance_Sensor_End();
        int32_t Position = Reflectance_Sensor_Position(sensor);
        Update_Robot_FSM(sensor, Position);
    }
}

int main(void)
{
    DisableInterrupts();
    Clock_Init48MHz();
    LED1_Init();
    LED2_Init();
    EUSCI_A0_UART_Init_Printf();
    Reflectance_Sensor_Init();
    Stage_Inputs_Init();
    SysTick_Interrupt_Init(SYSTICK_INT_NUM_CLK_CYCLES, SYSTICK_INT_PRIORITY);
    Motor_Init();
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task, TIMER_A1_INT_CCR0_VALUE);
    EnableInterrupts();
    while (1)
    {
        Update_Stage_LED();
    }
}