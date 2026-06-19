/*!
 * \brief This library builds on the message.h library, which implements
 *        a simple protocol for exchanging messages over a serial
 *        communication line.
 *
 * \author Caspar Treijtel
 *
 *
 * Manager message contents
 * =========================
 *  S0 -> sensor ID : identifation of the sensor, currently only ADC (id=1) and
 *                    accelerometer(id=2) are supported.
 *  C0 -> command   : a byte that encodes information in a format that dependsx
 *                    on the specific sensor. For more information see below.
 *
 * -------------------------
 *      S0 == 1 (ADC)
 * -------------------------
 *    [  s0  ]   [ c7 c6 c5 c4 ] [ c3 c2 c1 c0 ]
 *    [ 0x01 ]   [   subject   ] [    value    ]
 *
 *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x0 (disable sensor)
 *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x1 (enable sensor)
 *   [c7-c4]==0x2 (filtering)      [c3-c0]==0x0 (disable filter, raw data)
 *   [c7-c4]==0x2 (filtering)      [c3-c0]==0x1 (enable filter, moving avg)
 *   [c7-c4]==0x3 (frequency*)     [c3-c0]==see freq. table below
 *   *) not all frequencies are supported, see frequency table below
 *
 * -------------------------
 *  S0 == 2 (accelerometer)
 * -------------------------
 *    [  s0  ]   [ c07 c06 c05 c04 ] [ c03 c02 c01 c00 ]
 *    [ 0x02 ]   [     subject     ] [      value      ]
 *
 *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x0 (disable sensor)
 *   [c7-c4]==0x1 (enable/disable) [c3-c0]==0x1 (enable sensor)
 *   [c7-c4]==0x2 (filtering)      [c3-c0]==0x0 (disable filter, raw data)
 *   [c7-c4]==0x2 (filtering)      [c3-c0]==0x1 (enable filter, lpfilter)
 *   [c7-c4]==0x3 (frequency*)     [c3-c0]==see freq. table below
 *   *) not all frequencies are supported, see frequency table below
 *
 * ---------------------------------
 *   S0 == 3 (button press event)
 * ---------------------------------
 *    The third 'sensor' (S0=0x03) is represented by 5 buttons. For this
 *    sensor no commands are implemented yet. The buttons will deliver
 *    button pressed events messages to the PC.
 *
 *
 *   Frequency table ADC:           Frequency table accelerometer:
 *    |-------|----------------|     |-------|----------------|
 *    | c3-c0 | Frequency (Hz) |     | c3-c0 | Frequency (Hz) |
 *    |-------|----------------|     |-------|----------------|
 *    |  0x0  |        0.5     |     |  -    |       -        |
 *    |  0x1  |        1.0     |     |  -    |       -        |
 *    |  0x2  |        2.0     |     |  -    |       -        |
 *    |  0x3  |        5.0     |     |  -    |       -        |
 *    |  0x4  |       10.0     |     |  -    |       -        |
 *    |  0x5  |       25.0     |     |  -    |       -        |
 *    |  0x6  |       50.0     |     |  0x8  |      50.0      |
 *    |  0x7  |       62.5     |     |  0x9  |      62.5      |
 *    |  0x8  |      100.0     |     |  0xA  |     100.0      |
 *    |  0x9  |      125.0     |     |  0xB  |     125.0      |
 *    |  0xA  |      250.0     |     |  0xC  |     250.0      |
 *    |  0xB  |      500.0     |     |  0xD  |     500.0      |
 *    |  0xC  |     1000.0     |     |  0xE  |    1000.0      |
 *    |-------|----------------|     |-------|----------------|
 */

#ifndef SENSOR_MESSAGES_H
#define SENSOR_MESSAGES_H

#include "message.h"

extern MessageBuffer *mbrx, *mbtx;

// Code for each sensor to identify itself in a message
#define SENSOR_ID_ADC                   0x01
#define SENSOR_ID_ACCELEROMETER         0x02
#define SENSOR_ID_BUTTON                0x03

// Number of data bytes that are sent in a message for each specific sensor
#define SENSOR_MESSAGES_ADC_N           2
#define SENSOR_MESSAGES_ACCELEROMETER_N 6
#define SENSOR_MESSAGES_BUTTON_N        1

#define SENSOR_CMD_SUB_ADC_gm           0xF0
#define SENSOR_CMD_SUB_ADC_ENABLE_gc    0x10
#define SENSOR_CMD_SUB_ADC_FILTER_gc    0x20
#define SENSOR_CMD_SUB_ADC_FREQ_gc      0x30

#define SENSOR_CMD_VAL_ADC_gm           0x0F
#define SENSOR_CMD_VAL_ADC_ENABLE_gc    0x01
#define SENSOR_CMD_VAL_ADC_FILTER_gc    0x01
#define SENSOR_CMD_VAL_ADC_FREQ_0_5_gc  0x00
#define SENSOR_CMD_VAL_ADC_FREQ_1_gc    0x01
#define SENSOR_CMD_VAL_ADC_FREQ_2_gc    0x02
#define SENSOR_CMD_VAL_ADC_FREQ_5_gc    0x03
#define SENSOR_CMD_VAL_ADC_FREQ_10_gc   0x04
#define SENSOR_CMD_VAL_ADC_FREQ_25_gc   0x05
#define SENSOR_CMD_VAL_ADC_FREQ_50_gc   0x06
#define SENSOR_CMD_VAL_ADC_FREQ_62_5_gc 0x07
#define SENSOR_CMD_VAL_ADC_FREQ_100_gc  0x08
#define SENSOR_CMD_VAL_ADC_FREQ_125_gc  0x09
#define SENSOR_CMD_VAL_ADC_FREQ_250_gc  0x0A
#define SENSOR_CMD_VAL_ADC_FREQ_500_gc  0x0B
#define SENSOR_CMD_VAL_ADC_FREQ_1000_gc 0x0C

#define SENSOR_CMD_SUB_ACC_gm           0xF0
#define SENSOR_CMD_SUB_ACC_ENABLE_gc    0x10
#define SENSOR_CMD_SUB_ACC_FILTER_gc    0x20
#define SENSOR_CMD_SUB_ACC_FREQ_gc      0x30

#define SENSOR_CMD_VAL_ACC_gm           0x0F
#define SENSOR_CMD_VAL_ACC_ENABLE_gc    0x01
#define SENSOR_CMD_VAL_ACC_FILTER_gc    0x01
#define SENSOR_CMD_VAL_ACC_FREQ_50_gc   0x08
#define SENSOR_CMD_VAL_ACC_FREQ_62_5_gc 0x09
#define SENSOR_CMD_VAL_ACC_FREQ_100_gc  0x0A
#define SENSOR_CMD_VAL_ACC_FREQ_125_gc  0x0B
#define SENSOR_CMD_VAL_ACC_FREQ_250_gc  0x0C
#define SENSOR_CMD_VAL_ACC_FREQ_500_gc  0x0D
#define SENSOR_CMD_VAL_ACC_FREQ_1000_gc 0x0E

void sensor_msg_init(void);
void sensor_rcv_byte(uint8_t);

void maybe_process_command(void);

void sensor_send_msg_adc(uint16_t data);
void sensor_send_msg_accelerometer(uint8_t *data);
void sensor_send_msg_button(uint8_t btn_idx);

#endif // SENSOR_MESSAGES_H
