/***************************************************************************
 *                                                                         *
 *   UPTEXT.C                                                              *
 *                                                                         *
 *   upper_text() turns a text into capitals.                              *
 *                                                                         *
 **************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

/*
Turns a text into capitals.  Returns the end of the text.
*/
char* upper_text(         /* turn a text into capitals            */
                 char* s) /*   the text                           */
{
  regguard();
  while (*s) {
    *s = toupper(*s);
    ++s;
  }
  return (s);
}
