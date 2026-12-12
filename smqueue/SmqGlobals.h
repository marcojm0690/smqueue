/*
* Copyright 2008 Free Software Foundation, Inc.
* Copyright 2011, 2013, 2014 Range Networks, Inc.
*
* This software is distributed under multiple licenses;
* see the COPYING file in the main directory for licensing
* information for this specific distribuion.
*
* This use of this software may be subject to additional restrictions.
* See the LEGAL file in the main directory for details.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
*/


/*
 * SmqGlobals.h
 *
 *  Created on: Nov 21, 2013
 *      Author:
 */

#ifndef SMQGLOBALS_H_
#define SMQGLOBALS_H_
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <string>


// NOTE: this used to #define CLOCK_REALTIME 0 here ("Fix this svgfix"),
// overriding <time.h>'s own (correct, already-included above) clockid_t
// enum constant with a plain int literal. That happened to still work in C
// (which allows an implicit int->enum conversion at a call site), but not
// in C++, where clock_gettime(CLOCK_REALTIME, ...) then fails to resolve
// with "no known conversion from 'int' to 'clockid_t'". <time.h> already
// defines CLOCK_REALTIME correctly on every platform this needs to build
// on; removed.
#define NS_IN_SEC 1000000000L  // Number of nano seconds in a second

//#define mq_printf(str, arg...) printf("%d : "str, getpid(), ##arg)  // Original
// NOTE: the space between the string literal and "str" below is required as
// of C++11: without it, "..."str tokenizes as a user-defined-literal (the
// identifier becomes the ud-suffix), and since "str" isn't a valid
// (underscore-prefixed) suffix, that's ill-formed -- a hard error under any
// C++11-or-later standard, not just a style nit.
#define mq_printf(str, arg...) printf("ms:%lu tid:%lu: " str, getCurrentMS(), pthread_self(), ##arg)
int WriteUDPMessage(char* Buffer, int BufferSize, std::string IPAddress, int portNum);


class SmqGlobals {
public:
	SmqGlobals();
	virtual ~SmqGlobals();
};

extern unsigned long getCurrentMS();
extern unsigned long getMSFromtimespec(struct timespec tv);
extern struct timespec addTimespec(struct timespec tv1, struct timespec tv2);
extern void msSleep(int ms);
extern time_t msgettime();
extern unsigned long getCurrentSeconds();

#endif /* SMQGLOBALS_H_ */
