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
 * カップラーメンタイマ用デバイス操作関数群の定義
 *
 */

#include "device.h"

/*
 * LED接続ポート
 *
 * 教材ボードのLED1-4はプログラマブル入出力ポートEに
 * インバータを介して接続されている．
 */

/*
 * プログラマブル入出力ポートE関連レジスタ
 */
#define BREG_PORTE_PDR      ((volatile unsigned char *)0x0008C00E)  /* ポートE方向レジスタ          */
#define BREG_PORTE_PODR     ((volatile unsigned char *)0x0008C02E)  /* ポートE出力データレジスタ    */
#define BREG_PORTE_PIDR     ((volatile unsigned char *)0x0008C04E)  /* ポートE入力データレジスタ    */
#define BREG_PORTE_PMR      ((volatile unsigned char *)0x0008C06E)  /* ポートEモードレジスタ        */


/*
 *  LED接続ポート初期化
 */
void
led_init(void){
    /* 方向レジスタ出力設定 */
    *BREG_PORTE_PDR = (*BREG_PORTE_PDR | LED_MASK);

    /* 初期状態は消灯とする */
    *BREG_PORTE_PODR = (*BREG_PORTE_PODR & ~LED_MASK);

    /* 汎用入出力ポートに設定 */
    *BREG_PORTE_PMR = (*BREG_PORTE_PMR & ~LED_MASK);
}


/*
 *  LED接続ポート書き込み
 */
void
led_out(unsigned char led_data){
    *BREG_PORTE_PODR = ((*BREG_PORTE_PODR & ~LED_MASK) | (led_data & LED_MASK));
}


/*
 * スライドスイッチ接続ポート
 *
 * 教材ボードのSW1-4はプログラマブル入出力ポートEに
 * 接続されている．
 */

/*
 * スライドスイッチ接続ポート初期化
 */
void
switch_slide_init(void){
    unsigned char reg;

    /* 入力ポートに設定 */
    reg = *BREG_PORTE_PDR;
    reg = reg & ~SW_MASK;
    *BREG_PORTE_PDR = reg;

    /* 汎用入出力ポートに設定 */
    reg = *BREG_PORTE_PMR;
    reg = reg & ~SW_MASK;
    *BREG_PORTE_PMR = reg;
}

/*
 * スライドスイッチ状態の読み込み
 */
unsigned char
switch_slide_sense(void){
    return (*BREG_PORTE_PIDR & SW_MASK);
}


/*
 * PUSHスイッチ接続ポート
 *
 * 教材ボードのPUSH1-2はプログラマブル入出力ポート0に
 * インバータを介して接続されている．
 */

/*
 * プログラマブル入出力ポート0関連レジスタ
 */
#define BREG_PORT0_PDR      ((volatile unsigned char *)0x0008C000)  /* ポート0方向レジスタ          */
#define BREG_PORT0_PODR     ((volatile unsigned char *)0x0008C020)  /* ポート0出力データレジスタ    */
#define BREG_PORT0_PIDR     ((volatile unsigned char *)0x0008C040)  /* ポート0入力データレジスタ    */
#define BREG_PORT0_PMR      ((volatile unsigned char *)0x0008C060)  /* ポート0モードレジスタ        */


/*
 * PUSHスイッチ接続ポート初期化
 */
void
switch_push_init(void){
    /* 入力ポートに設定 */
    *BREG_PORT0_PDR = (*BREG_PORT0_PDR & ~PUSH_MASK);

    /* 汎用入出力ポートに設定 */
    *BREG_PORT0_PMR = (*BREG_PORT0_PMR & ~PUSH_MASK);
}


/*
 * PUSHスイッチ状態の読み込み
 */
unsigned char
switch_push_sense(void){
    return (*BREG_PORT0_PIDR & PUSH_MASK);
}


/*
 * レジスタライトプロテクション関連のレジスタ
 */
#define HREG_SYSTEM_PRCR    ((volatile unsigned short *)0x000803FE) /* プロテクトレジスタ   */

/*
 * レジスタライトプロテクション関連の設定値
 */
#define PRCR_PRC1           0x0002  /* 消費電力低減機能関連レジスタへの書き込み許可 */
#define PRCR_PRKEY          0xA500  /* PRCキーコードビット                          */

/*
 * 消費電力低減機能関連のレジスタ
 */
#define WREG_MSTP_MSTPCRA   ((volatile unsigned int *)0x00080010)   /* モジュールストップコントロールレジスタA  */

/*
 * 消費電力低減機能関連の設定値
 */
#define MSTPCRA_MSTPA13     (1<<13) /* TPU0のモジュールストップ設定 */

/*
 * 16ビットタイマパルスユニットTPU0関連のレジスタ
 */
#define BREG_TPUA_TSTR      ((volatile unsigned char  *)0x00088100) /* タイマスタートレジスタ       */
#define BREG_TPU0_TCR       ((volatile unsigned char  *)0x00088110) /* タイマコントロールレジスタ   */
#define BREG_TPU0_TMDR      ((volatile unsigned char  *)0x00088111) /* タイマモードレジスタ         */
#define BREG_TPU0_TIER      ((volatile unsigned char  *)0x00088114) /* タイマ割込み許可レジスタ     */
#define BREG_TPU0_TSR       ((volatile unsigned char  *)0x00088115) /* タイマステータスレジスタ     */
#define HREG_TPU0_TGRA      ((volatile unsigned short *)0x00088118) /* タイマジェネラルレジスタA    */

/*
 * 16ビットタイマパルスユニットTPU0関連の設定値
 */
#define TSTR_CST0           0x01                    /* TCNTカウンタスタート                             */
#define TCR_TPSC            0x03                    /* タイマプリスケーラ   PCLK/64                     */
#define TCR_CKEG            0x00                    /* 入力クロックエッジ   立ち下がりエッジでカウント  */
#define TCR_CCLR            0x20                    /* カウンタクリア要因   TGRAレジスタのコンペアマッチ*/
#define TIER_TGIEA          0x01                    /* TGRA割り込み許可ビット                           */
#define TIMER_COUNT         (48000000/64/1000-1)    /* 1/1000 = 1msec                                   */

/*
 * 16ビットタイマパルスユニットTPU0関連のフラグ
 */
#define TSR_TGFA            0x01    /* TGRAのコンペアマッチが発生   */


/*
 * 16ビットタイマパルスユニットTPU0初期化
 *
 * 1msec周期でタイムアウトするよう設定しスタート
 */
void
tpu0_init(void){

    /* TPU0を使用するための準備 */
    *HREG_SYSTEM_PRCR   = (PRCR_PRKEY | PRCR_PRC1);                 /* レジスタライトプロテクションを解除   */
    *WREG_MSTP_MSTPCRA  = (*WREG_MSTP_MSTPCRA & ~MSTPCRA_MSTPA13);  /* TPU0のモジュールストップを解除       */
    *HREG_SYSTEM_PRCR   = PRCR_PRKEY;                               /* レジスタライトプロテクションを再設定 */

    /* タイマ停止 */
    *BREG_TPUA_TSTR     = (*BREG_TPUA_TSTR & ~TSTR_CST0);

    /* TPU0の設定 */
    *BREG_TPU0_TCR      = (TCR_CCLR | TCR_CKEG | TCR_TPSC);
    *BREG_TPU0_TMDR     = 0;

    /* カウント値の設定 */
    *HREG_TPU0_TGRA     = TIMER_COUNT;

    /* タイマ割込み許可 */
    *BREG_TPU0_TIER     = (*BREG_TPU0_TIER | TIER_TGIEA);

    /* スタート */
    *BREG_TPUA_TSTR     = (*BREG_TPUA_TSTR | TSTR_CST0);
}


/*
 * 割り込みコントローラ関連のレジスタ
 */
#define BREG_ICU_IR126      ((volatile unsigned char *)(0x00087000+126))    /* 割り込み要求レジスタ                 */
#define BREG_ICU_IER126     ((volatile unsigned char *)(0x00087200+126/8))  /* 割り込み要求許可レジスタ             */
#define BREG_ICU_IPR126     ((volatile unsigned char *)(0x00087300+126))    /* 割り込み要求プライオリティレジスタ   */

/*
 * 割り込みコントローラ関連の設定値
 */
#define IER126_IEN          (1<<(126%8))    /* 割り込み要求許可ビット           */
#define IPR_MASK            0x0F            /* 割込み要因プライオリティのマスク */


/*
 * TPU0割込み初期化
 */
void
tpu0_int_init(unsigned char ilvl){
    /* 設定可能ビット以外をクリア */
    ilvl = (ilvl & IPR_MASK);

    /* 割り込みコントローラの設定 */
    *BREG_ICU_IPR126    = ilvl;                             /* プライオリティ               */
    *BREG_ICU_IR126     = 0;                                /* 割り込み要求レジスタをクリア */
    *BREG_ICU_IER126    = (*BREG_ICU_IER126 | IER126_IEN);  /* 割り込み要求許可             */
}


/*
 * LEDとスイッチの個別設定・読み込み関数群
 */

/*
 *  LEDの状態保存用変数
 */
unsigned char LedState;


/*
 *  LED1点灯制御
 */
void
set_led1_state(unsigned char state){
    if (state == ON) {
        LedState = LedState | LED1;
    } else {
        LedState = LedState & ~LED1;
    }
    led_out(LedState);
}


/*
 *  LED2点灯制御
 */
void
set_led2_state(unsigned char state){
    if (state == ON) {
        LedState = LedState | LED2;
    } else {
        LedState = LedState & ~LED2;
    }
    led_out(LedState);
}


/*
 *  LED4点灯制御
 */
void
set_led4_state(unsigned char state){
    if (state == ON) {
        LedState = LedState | LED4;
    } else {
        LedState = LedState & ~LED4;
    }
    led_out(LedState);
}
/*
 *  SW1の状態取得
 */
unsigned char
get_sw1_state(void){
if (switch_slide_sense() & SW1) {
        return ON;
    } else {
        return OFF;
    }
}


/*
 *  PUSH1の状態取得
 */
unsigned char
get_push1_state(void){
    if( switch_push_sense() & PUSH1) {
        return ON;
    } else {
        return OFF;
    }

}
