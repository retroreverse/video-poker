/***************************************************************************
 *                                                                         *
 *   SPR2.C                                                                *
 *                                                                         *
 *   spr2(), the printf-style front of the text ring of VSPR2.C.           *
 *                                                                         *
 **************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

/*
Formats text printf-style into the text ring (VSPR2.C) and returns it.
*/
char* spr2(           /* printf into the string ring          */
           char* fmt, /*   printf-style format                */
           ...)       /*   arguments for the format           */
{
  char* p;
  va_list ap;

  va_start(ap, fmt);
  p = vspr2(fmt, ap);
  return (p);
}
