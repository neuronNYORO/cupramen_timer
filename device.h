/*
 *  Copyright (C) 2006 by Nagoya University Extension Course for
 *                       Embedded Software Specialists(NEXCESS), JAPAN
 *                2014 by Nagoya University
 *                        Graduate School of Information Science
 *                        Center for Embedded Computing Systems(NCES), JAPAN
 *                2014 by Mitsuhiro Matsuura
 */

/*
 *
 * カップラーメンタイマ用デバイス操作関数群の外部宣言
 *
 */

/*
 * ポートEのLED接続ビット
 */
#define LED1        0x08
#define LED2        0x04
#define LED3        0x02
#define LED4        0x01
#define LED_MASK    (LED1 | LED2 | LED3 | LED4)


/*
 *  LED接続ポート初期化
 */
extern void led_init(void);


/*
 * ポートEのスライドスイッチ接続ビット
 */
#define SW1     0x10
#define SW2     0x20
#define SW3     0x40
#define SW4     0x80
#define SW_MASK (SW1 | SW2 | SW3 | SW4)


/*
 * スライドスイッチ接続ポート初期化
 */
extern void switch_slide_init(void);


/*
 * PUSHスイッチ接続ビット
 */
#define PUSH1       0x20
#define PUSH2       0x80
#define PUSH_MASK   (PUSH1 | PUSH2)


/*
 * PUSHスイッチ接続ポート初期化
 */
extern void switch_push_init(void);


/*
 * 16ビットタイマパルスユニットTPU0初期化
 *
 * 1msec周期でスタートする
 */
extern void tpu0_init(void);



/*
 * 16ビットタイマパルスユニットTPU0割込み初期化
 */
extern void tpu0_int_init(unsigned char ilvl);


/*
 * LEDとスイッチの状態マクロ
 */
#define ON  1   /* LEDやスイッチON状態  */
#define OFF 0   /* LEDやスイッチOFF状態 */


/*
 * LEDとスイッチの個別設定・読み込み関数群
 */
extern void set_led1_state(unsigned char state);
extern void set_led2_state(unsigned char state);
extern void set_led4_state(unsigned char state);
extern unsigned char get_sw1_state(void);
extern unsigned char get_push1_state(void);
