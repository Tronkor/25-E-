#ifndef STEP_MOTOR_H
#define STEP_MOTOR_H
#include "ti_msp_dl_config.h"

// //学不会电磁场的代码：
// volatile struct STEP_MOTOR
// {
//     //当前步
//     volatile static uint8_t current_step;

//     //目标步
//     volatile static int remain_step;

//     //电机编号
//     volatile static uint8_t number;
// };

// void step(struct STEP_MOTOR *step_motor, int8_t dir);

//我自己写的
void motorA_go_steps(uint32_t steps, uint8_t dir);
void motorB_go_steps(uint32_t steps, uint8_t dir);

void Up(void);
void Down(void);

void Left_fast(void);
void Left_slow(void);
void Right_fast(void);
void Right_slow(void);
void Right_AB(void);
void Right_CD(void);

void stepA(void);
void stepB(void);

void Fast_StepA(void);
void Fast_StepB(void);

#endif

