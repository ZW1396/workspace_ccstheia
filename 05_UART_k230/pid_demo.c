/*******************************************************************************
 * @file        pid_demo
 * @author      eternal_fu
 * @version     V0.0.1
 * @brief       ʵ����PID��ʽ�����ֻ��ıջ����ƣ�����PID���ܺ���
 * @Date 2024-12-11 15:25:07
 * @LastEditTime 2024-12-11 16:35:47
 * @**************************************************************************** 
 * @attention   �޸�˵��
 * @    �汾��      ����         ����      ˵��
 *******************************************************************************/
#include "pid_demo.h"

/* �������ܺ��� */
void pid_formula_incremental(PID_T * _tpPID);
void pid_formula_positional(PID_T * _tpPID);
void pid_out_limit(PID_T * _tpPID);

/* ��ǰϵͳ��PID */
PID_T g_tAnglePID = {0};        /* �ǶȻ� */
PID_T g_tLeftMotorPID = {0};    /* �����ٶȻ� */
PID_T g_tRightMotorPID = {0};   /* �����ٶȻ� */
//...��2��

/*******************************************************************************
 * @brief   
 * @return {*}
 * @note    none
 *******************************************************************************/
static void pid_InitVal(void)
{
	/* ϵͳ - �ǶȻ� */
	g_tAnglePID.kp = 1.0;		        // ����
	g_tAnglePID.ki = 2.3;			    // ����
	g_tAnglePID.kd = 21.61;			    // ΢��
	g_tAnglePID.target = 0;			    // Ŀ��ֵ[�������ⲿ����]
	g_tAnglePID.limit = 0;		        // �޷�ֵ

    /* ϵͳ - �����ٶȻ� */
	g_tLeftMotorPID.kp = 0.0;		    // ����
	g_tLeftMotorPID.ki = 0.0;			// ����
	g_tLeftMotorPID.kd = 0.0;			// ΢��
	g_tLeftMotorPID.target = 0;			// Ŀ��ֵ[�������ⲿ����]
	g_tLeftMotorPID.limit = 0;		    // �޷�ֵ

    /* ϵͳ - �����ٶȻ� */
	g_tRightMotorPID.kp = 0.0;		    // ����
	g_tRightMotorPID.ki = 0.0;			// ����
	g_tRightMotorPID.kd = 0.0;			// ΢��
	g_tRightMotorPID.target = 0;		// Ŀ��ֵ[�������ⲿ����]
	g_tRightMotorPID.limit = 0;		    // �޷�ֵ
	
	//��3��
}


/* ���������������������������������������������������� ���û����õ�API ���������������������������������������������������� */
/*******************************************************************************
 * @brief   
 * @return {*}
 * @note    none
 *******************************************************************************/
void pid_Init(void)
{
    pid_InitVal();
}

/* ���������������������������������������������������� �ջ�����[�������outֵ] ���������������������������������������������������� */
/*******************************************************************************
 * @brief   �Ƕȱջ����ƺ���[�ǶȻ�]
 * @return {*}
 * @note    ��λ��ʽ�У�P-�����ԣ�I-׼ȷ�ԣ�D-�ȶ��ԡ�һ�㰴˳���P,D��
 *******************************************************************************/
void pid_closeloop_angle(float _angle_target)
{
    /* [����Ŀ��ֵ] */
    g_tAnglePID.target = _angle_target;

    /* [��ȡ����ֵ/��ǰֵ] - ��ȡ��ǰ�Ƕ� */
    // g_tAnglePID.current = MPUGETDATA(&);

    /* [ͨ��PID��ʽ����PID���ֵ] */
    pid_formula_positional(&g_tAnglePID);
    
    /* [�޷�PID���] */
    pid_out_limit(&g_tAnglePID);
}

/*******************************************************************************
 * @brief   ����ջ����ƺ���[�ٶȻ�]
 * @return {*}
 * @note    ������ʽ�У�P-�ȶ��ԣ�I-�����ԣ�D-׼ȷ�ԡ�һ�㰴˳���I,P��
 *			�����outֵ���������ط�car_run(out1, out2);
 *******************************************************************************/
void pid_closeloop_motor(float _left_target, float _right_target)
{
    /* [����Ŀ��ֵ] */
    g_tXPID.target = _left_target;
    g_tXPID.target = _right_target;

    /* [��ȡ����ֵ/��ǰֵ] - ��ȡ��ǰ˫���ٶ�(current) */
    // g_tLeftMotorPID.current = ���ֵ�ǰ�ٶ�
    // g_tRightMotorPID.current = ���ֵ�ǰ�ٶ�

    /* [ͨ��PID��ʽ����PID���ֵ] */
    pid_formula_positional(&g_tXPID);
    pid_formula_positional(&g_tYPID);
    
    /* [�޷�PID���] */
    pid_out_limit(&g_tXPID);
    pid_out_limit(&g_tYPID);
}

//��4�������Լ��ջ�����



/* ���������������������������������������������������� PID��صĹ��ܺ��� ���������������������������������������������������� */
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
 * @brief   ����ʽPID��ʽ
 * @return {*}
 * @note    ������ʽ�У�P-�ȶ��ԣ�I-�����ԣ�D-׼ȷ�ԡ�һ�㰴˳���I,P��
 * @param {PID_T *} _tpPID  ����Ҫ�����PID�����ָ��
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
 * @brief   λ��ʽPID��ʽ
 * @return {*}
 * @note    ��λ��ʽ�У�P-�����ԣ�I-׼ȷ�ԣ�D-�ȶ��ԡ�һ�㰴˳���P,D��
 * @param {PID_T *} _tpPID  ����Ҫ�����PID�����ָ��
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
