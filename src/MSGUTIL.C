#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   MSGUTIL.C                                                             *
 *                                                                         *
 *   Formatted-output helpers for Video Poker. vprf() and vprfmsg()         *
 *   are the versions of prf() and prfmsg() that take the arguments as     *
 *   a list.  Every call goes through regguard() first.                    *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   MSGUTIL.C                                                             *
 *                                                                         *
 *   Formatted-output helpers for Video Poker.  vprf() and vprfmsg()       *
 *   are the versions of prf() and prfmsg() that take the arguments as     *
 *   a list.  Every call goes through regguard() first.                    *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

/*
Formats text into the kernel's output buffer and moves the buffer
pointer past it, like prf() does.  Called by vprfmsg() and
fatalmsg().  regguard() runs first, on every call.
*/
void vprf(            /* format into the output buffer        */
          char* fmt,  /*   printf-style format                */
          va_list ap) /*   the caller's arguments             */
{
  /* the registration guard runs on every call */
  regguard();
  /* format into the kernel's output buffer */
  vsprintf(prfptr, fmt, ap);
  /* and move the buffer pointer past the text */
  prfptr += strlen(prfptr);
}

/*
Takes message number msgno from the module's message file and formats it
with the caller's arguments into the output buffer (through vprf()).
*/
void vprfmsg(            /* vprf() of a message from the .MSG    */
             int msgno,  /*   message number in the .MSG file    */
             va_list ap) /*   the caller's arguments             */
{
  /* the message text is the format */
  vprf(getmsg(msgno), ap);
}
