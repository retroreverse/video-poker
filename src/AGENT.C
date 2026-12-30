/***************************************************************************
 *   AGENT.C                                                               *
 *                                                                         *
 *   Takes the requests ("dynapaks") of client programs from the server    *
 *   and gives them to the module's hdlread() and hdlwrite().              *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
char *reqbuf=NULL;
int reqbufsize=0;
#else
char *reqbuf;
unsigned reqbufsize;
#endif
int reqdirection;
struct saunam *reqsau;
char *reqname;
#ifdef GCWINNT
unsigned short reqlen;
#else
unsigned reqlen;
#endif
char *reqdata;
#ifdef GCWINNT
unsigned short rsplen;
#else
unsigned rsplen;
#endif
char *rspdata;
#ifdef GCWINNT
struct flddef *rspfda;
#endif

void
agent_read(                        /* the client asks for something          */
int direction,
struct saunam *name)
{
     int code;

     reqdirection=direction;
     reqsau=name;
     reqname=cnvs2d(reqsau);
     begin_reply();
     if ((code=hdlread()) != 0) {
          put_reply_code(code);
#ifdef GCWINNT
          rsp2read(reqsau,rsplen,rspdata,rspfda);
#else
          rsp2read(reqsau,rsplen,rspdata,NULL);
#endif
     }
     else {
          rejectreq();
     }
     clrprf();
}

void
#ifdef GCWINNT
agent_write(                       /* the client sends something             */
struct saunam *name,
unsigned short length,
void *value)
#else
agent_write(                       /* the client sends something             */
struct saunam *name,
unsigned length,
void *value)
#endif
{
     int code;
#ifndef GCWINNT
     unsigned need;
#endif

#ifdef GCWINNT
     if (length+1 > reqbufsize) {
          reqbufsize=length+1;
#else
     if ((need=length+1) > reqbufsize) {
          reqbufsize=need;
#endif
          if (reqbuf != NULL) {
               free(reqbuf);
          }
          reqbuf=alcmem(reqbufsize);
     }
     setmem(reqbuf,reqbufsize,0);
     movmem(value,reqbuf,length);
     reqsau=name;
     reqlen=length;
     reqdata=reqbuf;
     reqname=cnvs2d(reqsau);
     begin_reply();
     if ((code=hdlwrite()) != 0) {
          put_reply_code(code);
#ifdef GCWINNT
          rsp2write(TRUE,rsplen,rspdata,rspfda);
#else
          rsp2write(TRUE,rsplen,rspdata,NULL);
#endif
     }
     else {
          rejectreq();
     }
     clrprf();
}

void
agent_done(void)                   /* nothing to do after a transfer         */
{
}

#ifdef GCWINNT
/* The released module never calls this one: the linker searched the C library
   before this library, so the agent table got the C library's abort(). */
#endif
void
#ifdef GCWINNT
abort(void)                        /* a transfer was broken off              */
#else
agent_abort(void)
#endif
{
}

void
begin_reply(void)                  /* unless told otherwise it is prfbuf     */
{
     clrprf();
     rspdata=prfbuf;
     rsplen=REPLY_TEXT;
}
