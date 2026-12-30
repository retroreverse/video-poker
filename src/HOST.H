#ifdef GCWINNT
/***************************************************************************
 *   HOST.H                                                                *
 *                                                                         *
 *   The host's interface: Worldgroup 3 for Windows NT.                    *
 ***************************************************************************/
#ifndef HOST_H
#define HOST_H

#include "gcomm.h"
#include "majorbbs.h"
#include "gcspsrv.h"
#include "vbdatim.h"

#define HOSTNAME "WG3NT"           /* part of the text a key is made from    */

#endif
#else
/***************************************************************************
 *   HOST.H                                                                *
 *                                                                         *
 *   The host's interface.  The sources use the names of the Worldgroup 3  *
 *   SDK.  WG12 is defined for the Worldgroup 1/2 version.                 *
 ***************************************************************************/
#ifndef HOST_H
#define HOST_H

#include "gcomm.h"
#include "majorbbs.h"
#include "gcspsrv.h"
#include "vbdatim.h"

#ifdef WG12

#define HOSTNAME "WG12"            /* part of the text a key is made from    */

typedef FILE *HMCVFILE;            /* an open message file                   */
typedef BTVFILE DFAFILE;

#define dfaOpen(name,length,owner)   opnbtv(name,length)
#define dfaClose(file)               clsbtv(file)
#define dfaSetBlk(file)              setbtv(file)
#define dfaRstBlk()                  rstbtv()
#define dfaQueryEQ(key,keynum)       qeqbtv(key,keynum)
#define dfaGetEQ(record,key,keynum)  geqbtv(record,key,keynum)
#define dfaAcqEQ(record,key,keynum)  acqbtv(record,key,keynum)
#define dfaInsert(record)            insbtv(record)
#define dfaUpdate(record)            updbtv(record)
#define dfaDelete()                  delbtv()

/* a data packet has no field definitions yet */
#define rsp2read(name,length,value,fields)   rsp2read(name,length,value)
#define rsp2write(ok,length,value,fields)    rsp2write(ok,length,value)
#define senddpk(chan,app,priority,name,length,value,fields) \
        senddpk(chan,app,priority,name,length,value)

#define usroff(chan)                 (&user[chan])
#define usrcls                       class

#else

#define HOSTNAME "WG3D"            /* part of the text a key is made from    */

#endif

#endif
#endif
