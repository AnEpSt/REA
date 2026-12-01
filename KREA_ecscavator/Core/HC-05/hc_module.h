/*
 * hc_module.h
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: epikh
 */

#ifndef HC_05_HC_MODULE_H_
#define HC_05_HC_MODULE_H_

#define REQ_LEN	10

#include <stdint.h>

void configure_blue(void);
void configure_ATCMD(void);


void ResetHC(void);
void Change_to_AT(void);
void Tx_Packet_HC(void);

#endif /* HC_05_HC_MODULE_H_ */
