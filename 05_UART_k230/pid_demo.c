/*******************************************************************************
 * @file        pid_demo
 * @author      eternal_fu
 * @version     V0.0.1
 * @brief       实现了PID公式，各种环的闭环控制，部分PID功能函数
 * @Date 2024-12-11 15:25:07
 * @LastEditTime 2024-12-11 16:35:47
 * @**************************************************************************** 
 * @attention   修改说明
 * @    版本号      日期         作者      说明
 *******************************************************************************/
#include "pid_demo.h"

/* 声明功能函数 */
void pid_formula_incremental(PID_T * _tpPID);
void pid_formula_positional(PID_T * _tpPID);
void pid_out_limit(PID_T * _tpPID);

/* 当前系统的PID */
PID_T g_tAnglePID = {0};        /* 角度环 */
PID_T g_tLeftMotorPID = {0};    /* 左轮速度环 */
PID_T g_tRightMotorPID = {0};   /* 右轮速度环 */
//...【2】

/*******************************************************************************
 * @brief   
 * @return {*}
 * @note    none
 *******************************************************************************/
static void pid_InitVal(void)
{
	/* 系统 - 角度环 */
	g_tAnglePID.kp = 1.0;		        // 比例
	g_tAnglePID.ki = 2.3;			    // 积分
	g_tAnglePID.kd = 21.61;			    // 微分
	g_tAnglePID.target = 0;			    // 目标值[可以在外部调用]
	g_tAnglePID.limit = 0;		        // 限幅值

    /* 系统 - 左轮速度环 */
	g_tLeftMotorPID.kp = 0.0;		    // 比例
	g_tLeftMotorPID.ki = 0.0;			// 积分
	g_tLeftMotorPID.kd = 0.0;			// 微分
	g_tLeftMotorPID.target = 0;			// 目标值[可以在外部调用]
	g_tLeftMotorPID.limit = 0;		    // 限幅值

    /* 系统 - 右轮速度环 */
	g_tRightMotorPID.kp = 0.0;		    // 比例
	g_tRightMotorPID.ki = 0.0;			// 积分
	g_tRightMotorPID.kd = 0.0;			// 微分
	g_tRightMotorPID.target = 0;		// 目标值[可以在外部调用]
	g_tRightMotorPID.limit = 0;		    // 限幅值
	
	//【3】
}


/* —————————————————————————— 供用户调用的API —————————————————————————— */
/*******************************************************************************
 * @brief   
 * @return {*}
 * @note    none
 *******************************************************************************/
void pid_Init(void)
{
    pid_InitVal();
}

/* —————————————————————————— 闭环控制[仅计算出out值] —————————————————————————— */
/*******************************************************************************
 * @brief   角度闭环控制函数[角度环]
 * @return {*}
 * @note    在位置式中，P-快速性，I-准确性，D-稳定性【一般按顺序给P,D】
 *******************************************************************************/
void pid_closeloop_angle(float _angle_target)
{
    /* [更新目标值] */
    g_tAnglePID.target = _angle_target;

    /* [获取反馈值/当前值] - 获取当前角度 */
    // g_tAnglePID.current = MPUGETDATA(&);

    /* [通过PID公式计算PID输出值] */
    pid_formula_positional(&g_tAnglePID);
    
    /* [限幅PID输出] */
    pid_out_limit(&g_tAnglePID);
}

/*******************************************************************************
 * @brief   电机闭环控制函数[速度环]
 * @return {*}
 * @note    在增量式中，P-稳定性，I-快速性，D-准确性【一般按顺序给I,P】
 *			计算出out值后，在其他地方car_run(out1, out2);
 *******************************************************************************/
void pid_closeloop_motor(float _left_target, float _right_target)
{
    /* [更新目标值] */
    g_tLeftMotorPID.target = _left_target;
    g_tRightMotorPID.target = _right_target;

    /* [获取反馈值/当前值] - 获取当前双轮速度(current) */
    // g_tLeftMotorPID.current = 左轮当前速度
    // g_tRightMotorPID.current = 右轮当前速度

    /* [通过PID公式计算PID输出值] */
    pid_formula_positional(&g_tLeftMotorPID);
    pid_formula_positional(&g_tRightMotorPID);
    
    /* [限幅PID输出] */
    pid_out_limit(&g_tLeftMotorPID);
    pid_out_limit(&g_tRightMotorPID);
}

//【4】添加自己闭环控制



/* —————————————————————————— PID相关的功能函数 —————————————————————————— */
/*******************************************************************************
 * @brief   
 * @return {*}
 * @note    none
 * @param {PID_T *} _tpPID
 *******************************************************************************/
void pid_out_limit(PID_T * _tpPID)
{
    if(_tpPID->out > _tpPID->limit)
		_tpPID->out = _tpPID->limit;
    else if(_tpPID->out < -_tpPID->limit)
	    _tpPID->out = -_tpPID->limit;
}

/*******************************************************************************
 * @brief   增量式PID公式
 * @return {*}
 * @note    在增量式中，P-稳定性，I-快速性，D-准确性【一般按顺序给I,P】
 * @param {PID_T *} _tpPID  传入要运算的PID对象的指针
 *******************************************************************************/
void pid_formula_incremental(PID_T * _tpPID)
{
    _tpPID->error = _tpPID->target - _tpPID->current;															
    
	_tpPID->p_out = _tpPID->kp * (_tpPID->error - _tpPID->last_error);
	_tpPID->i_out = _tpPID->ki * _tpPID->error;
	_tpPID->d_out = _tpPID->kd * (_tpPID->error - 2 * _tpPID->last_error + _tpPID->last2_error);
	
	_tpPID->out += _tpPID->p_out + _tpPID->i_out + _tpPID->d_out;
	
	_tpPID->last2_error = _tpPID->last_error;																
	_tpPID->last_error = _tpPID->error;
}

/*******************************************************************************
 * @brief   位置式PID公式
 * @return {*}
 * @note    在位置式中，P-快速性，I-准确性，D-稳定性【一般按顺序给P,D】
 * @param {PID_T *} _tpPID  传入要运算的PID对象的指针
 *******************************************************************************/
void pid_formula_positional(PID_T * _tpPID)
{
    _tpPID->error =_tpPID->target- _tpPID->current  ;
	_tpPID->integral += _tpPID->error;
	
	_tpPID->p_out = _tpPID->kp * _tpPID->error;
	_tpPID->i_out = _tpPID->ki * _tpPID->integral;
	_tpPID->d_out = _tpPID->kd * (_tpPID->error - _tpPID->last_error);
	
	_tpPID->out =  _tpPID->p_out + _tpPID->i_out + _tpPID->d_out;		
	
	_tpPID->last_error = _tpPID->error;
}
