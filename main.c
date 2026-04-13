/*
 *  TOPPERS/JSP Educative Program
 *      Toyohashi Open Platform for Embedded Real-Time Systems/
 *      Just Standard Profile Kernel
 *
 *  Copyright (C) 2000-2003 by Embedded and Real-Time Systems Laboratory
 *                              Toyohashi Univ. of Technology, JAPAN
 *  Copyright (C) 2003-2004 by Platform Development Center
 *                              RICOH COMPANY,LTD. JAPAN
 *  Copyright (C) 2004      by Embedded and Real-Time Systems Laboratory
 *                              Nagoya Univ., JAPAN
 *  Copyright (C) 2005-2006 by Nagoya University Extension Course for
 *                             Embedded Software Specialists(NEXCESS), JAPAN
 *                2014      by Nagoya University
 *                             Graduate School of Information Science
 *                             Center for Embedded Computing Systems(NCES), JAPAN
 *                2014      by Mitsuhiro Matsuura
 *
 *  上記著作権者は，Free Software Foundation によって公表されている
 *  GNU General Public License の Version 2 に記述されている条件か，以
 *  下の(1)～(4)の条件を満たす場合に限り，本ソフトウェア（本ソフトウェ
 *  アを改変したものを含む．以下同じ）を使用・複製・改変・再配布（以下，
 *  利用と呼ぶ）することを無償で許諾する．
 *  (1) 本ソフトウェアをソースコードの形で利用する場合には，上記の著作
 *      権表示，この利用条件および下記の無保証規定が，そのままの形でソー
 *      スコード中に含まれていること．
 *  (2) 本ソフトウェアを再利用可能なバイナリコード（リロケータブルオブ
 *      ジェクトファイルやライブラリなど）の形で利用する場合には，利用
 *      に伴うドキュメント（利用者マニュアルなど）に，上記の著作権表示，
 *      この利用条件および下記の無保証規定を掲載すること．
 *  (3) 本ソフトウェアを再利用不可能なバイナリコードの形または機器に組
 *      み込んだ形で利用する場合には，次のいずれかの条件を満たすこと．
 *    (a) 利用に伴うドキュメント（利用者マニュアルなど）に，上記の著作
 *        権表示，この利用条件および下記の無保証規定を掲載すること．
 *    (b) 利用の形態を，別に定める方法によって，上記著作権者に報告する
 *        こと．
 *  (4) 本ソフトウェアの利用により直接的または間接的に生じるいかなる損
 *      害からも，上記著作権者を免責すること．
 *
 *  本ソフトウェアは，無保証で提供されているものである．上記著作権者は，
 *  本ソフトウェアに関して，その適用可能性も含めて，いかなる保証も行わ
 *  ない．また，本ソフトウェアの利用により直接的または間接的に生じたい
 *  かなる損害に関しても，その責任を負わない．
 *
 *  @(#) $Id: timer0.c,v 1.0 2004/02/06 14:55:24 roi Exp $
 */

/*
 *
 * カップラーメンタイマメインファイル
 *
 */

#include <machine.h>
#include "device.h"

/*
 *  プロトタイプ宣言
 */
void main(void);                /* メイン関数       */
void switch_process(void);      /* スイッチプロセス */
void timer_process(void);       /* タイマープロセス */
void base_time_handler(void);   /* タイマーハンドラ */

/*
 *  タイマプロセスの状態
 */
enum TIMER_MODE {
    STOP_TIMER_MODE,    /* 計時終了モード       */
    ACT_TIMER_MODE,     /* 計時中モード         */
    TIMEOUT_MODE        /* タイムアウトモード   */
};

/*
 *  イベントの定義
 */
#define EVT_TIMER_START 0x01
#define EVT_TIMER_STOP  0x02
#define EVT_TIMER_COUNT 0x04

/*
 * 各種定数
 */
#define TIMER_GRANULE    250    /* 時間単位                         */
#define TO_SEC             4    /* 1秒間の呼び出し回数              */
#define INIT_TIME         30    /* スタート時のタイムアウト時間     */
#define TIME_UNIT         30    /* 時間アップ単位                   */
#define TIMEOUT_BLINK     15    /* タイムアウト時の点滅時間         */
#define ACT_INTERVAL      10    /* タイマ動作通知LEDのインターバル  */
#define ACT_ON_TIME        1    /* タイマ動作通知LEDの点灯時間      */

#define TPU0_INT_LVL    0x04    /* TPU0割込みレベル */


/*
 *  グローバル変数の宣言
 */
volatile unsigned int BaseTime;      /* 基本時間カウンタ（ミリ秒） */
unsigned char Event;       /* イベントフラグ         */
unsigned char Sw1;        /* SW1の状態保存用変数   */
unsigned char Push1;      /* PUSH1の状態保存用変数 */



/*
 *  カップラーメンタイマーのメイン関数
 *  ハードウェアとデータの初期化後
 *  switch_processとtimer_processを250ms毎に
 *  起動する．
 */

void
main(void){
    unsigned int timer250 = TIMER_GRANULE;
    unsigned char sec = 0;
    unsigned char led1 = OFF;

    /*
     * ハードウェアの初期化
     */
    led_init();                     /* LED初期化                */
    switch_slide_init();            /* スライドスイッチ初期化   */
    switch_push_init();             /* プッシュスイッチ初期化   */
    tpu0_init();                    /* TPU0初期化               */

    tpu0_int_init(TPU0_INT_LVL);    /* TPU0割込み初期化         */

    BaseTime = 0;

    Event = 0;

    Sw1 = get_sw1_state();      /* 現在のSW1の取り込み      */
    Push1 = get_push1_state();  /* 現在のPUSH1の取り込み    */

    setpsw_i();     /* 割り込み許可 */

    for (;;) {
        /*
         *  時間単位(0.25秒)毎の呼び出し
         */
        if (timer250 <= BaseTime) {
            switch_process();
            timer_process();
            timer250 += TIMER_GRANULE;

            /*
             * 時間の表示：1秒経過
             */
            if (++sec == TO_SEC) {
                if(led1 == ON) {
                    led1 = OFF;
                } else {
                    led1 = ON;
                }
                sec = 0;
                set_led1_state(led1);
            }
        }
    }
}



/*
 *  タイマ用プロセス
 */
void
timer_process(void){
    static unsigned int max_time;
    static unsigned int current_time;
    static unsigned char timer_mode = STOP_TIMER_MODE;
    static unsigned char alarm = 0;
    static unsigned char led4 = OFF;

    if ( Event != 0) {   /* switch_processより通知 */
        if (Event & EVT_TIMER_START) {  /* 開始 */
            timer_mode = ACT_TIMER_MODE;
            current_time = 0;
            max_time = INIT_TIME*1000;
        }
        if (Event & EVT_TIMER_STOP) {   /* 停止 */
            timer_mode = STOP_TIMER_MODE;
            alarm = 0;
        }
        if (Event & EVT_TIMER_COUNT) {  /* 時間アップ */
            if (timer_mode == ACT_TIMER_MODE) {
                max_time += TIME_UNIT*1000;
            }
        }
        Event = 0;
    }

    /*
     * タイマー状態の判定
     */
    switch (timer_mode) {

      /* 計時中モード */
      case  ACT_TIMER_MODE: 
        if (current_time >= max_time) {
            /* タイムアウト */
            alarm = TIMEOUT_BLINK*TO_SEC;
            timer_mode = TIMEOUT_MODE;
            current_time = 0;
        } else if ((current_time % (ACT_INTERVAL*1000)) == 0) {
            /* 動作通知 */
            alarm = ACT_ON_TIME*TO_SEC;
        }
        current_time += TIMER_GRANULE;  /* タイムアップ */
        break;

      /* タイムアウトモード */
      case  TIMEOUT_MODE:
        /* 15秒間点滅したら計時終了モードに */
        if (current_time >= ((TIMEOUT_BLINK * TO_SEC) * TIMER_GRANULE)) {
            timer_mode = STOP_TIMER_MODE;
            alarm = 0;
        }
        current_time += TIMER_GRANULE;  /* タイムアップ */
        break;

      /* 計時終了モード */
      case  STOP_TIMER_MODE:
        break;

      default:
        break;
    }

    if (alarm > 0) {     
           /* LED4の点灯要求：250ms経過 */
        alarm--;
        if(alarm % 2 != 0) {
            led4 = ON;
        } else {
            led4 = OFF;
        }

    } else {                /* 点灯要求がなくLED4がオンなら消灯 */
        led4 = OFF;
    }

    set_led4_state(led4);   /* LED4の設定 */
}


/*
 *  スイッチプロセス
 */
void
switch_process(void){
    unsigned char sw;
   
    sw = get_sw1_state();
    if (Sw1 != sw) {
        if (sw == ON) {
            Event |= EVT_TIMER_START;

        } else {
            Event |= EVT_TIMER_STOP;
        }
        Sw1 = sw;
    }
    sw = get_push1_state();
    if (Push1 != sw) {
        if (sw == ON) {

            Event |= EVT_TIMER_COUNT;
           set_led2_state(ON);
        
        } else {
           
            set_led2_state(OFF);
        }
        Push1 = sw;
      

    }
}



/*
 *  割込みハンドラ指定
 */

#pragma interrupt (base_time_handler(vect=126))


/*
 *  TPU0割込みハンドラ
 *
 *  1m周期で呼び出される
 *  base_timeは起動からのミリ秒単位のカウントを持つ
 */
void
base_time_handler(void){
    BaseTime++;
}
