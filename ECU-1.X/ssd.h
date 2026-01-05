/* 
 * File:   ssd.h
 * Author: gurus
 *
 * Created on 13 October, 2025, 10:42 AM
 */

#ifndef SSD_H
#define	SSD_H

#define ZERO   0xE7
#define ONE   0x21
#define TWO   0xCB
#define THREE   0x6B
#define FOUR   0x2D
#define FIVE   0x6E
#define SIX   0xEE
#define SEVEN   0x23
#define EIGHT   0xEF
#define NINE   0x6F
unsigned char digits[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
void display(unsigned char *ssd);

#endif

