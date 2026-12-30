
/***************************************************************************
 *   REPLCODE.C                                                             *
 *                                                                          *
 *   Puts the code byte in front of the reply to a client program.          *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
put_reply_code(                    /* a reply may start with a code byte     */
int code)
{
     unsigned length;

     if (code > 0) {
          if (rspdata == prfbuf) {
               client_text(prfbuf);
          }
          if (rsplen == REPLY_TEXT) {
               length=strlen(rspdata)+1;
          }
          else {
               length=rsplen++;
          }
          movmem(rspdata,rspdata+1,length);
          *rspdata=code;
     }
}
