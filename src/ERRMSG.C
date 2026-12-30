/***************************************************************************
 *                                                                         *
 *   ERRMSG.C                                                              *
 *                                                                         *
 *   Fatal-error helper for Video Poker.  fatalmsg() writes the module's   *
 *   name and the text into the output buffer and hands the buffer to      *
 *   catastro(), which shuts the system down.                              *
 *                                                                         *
 **************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

/*
Fatal error: clears the output buffer, writes "<module name>: " and the
caller's text into it, and passes the whole buffer to catastro(), which
does not return.
*/
void fatalmsg(           /* report a fatal error and shut down   */
              char* fmt, /*   printf-style format                */
              ...)       /*   arguments for the format           */
{
  va_list ap;

  /* begin a new output text */
  clrprf();
  /* with the module's name */
  prf("%s: ", module[modstt]->descrp);
  /* then the caller's text */
  va_start(ap, fmt);
  vprf(fmt, ap);
  /* report it and shut the system down */
  catastro(prfbuf);
}
