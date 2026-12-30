/***************************************************************************
 *   KEYS.C                                                                *
 *                                                                         *
 *   Keys that options name.  A "!" before the name means that the user    *
 *   must not have the key, a "*" that being a Sysop is not enough.        *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

int
has_msg_key(                       /* has_key() of the key in an option      */
int msg)
{
     return(has_key(rawmsg(msg)));
}

int
has_key(                           /* does the present user have the key?    */
char *key)
{
     int own;
     int not;

     own=0;
     not=0;
     switch (*key) {
     case '*':
          own=1;
          if (*++key == '!') {
               not=1;
               key++;
          }
          break;
     case '!':
          not=1;
          if (*++key == '*') {
               own=1;
               key++;
          }
          break;
     }
     if (own) {
          if (not) {
               return(!has_own_key(key));
          }
          return(has_own_key(key));
     }
     if (not) {
          return(!haskey(key));
     }
     return(haskey(key));
}

int
has_own_msg_key(                   /* has_own_key() of the key in an option  */
int msg)
{
     return(has_own_key(rawmsg(msg)));
}

int
has_own_key(                       /* the same without the Sysop's rights    */
char *key)
{
     int rc;
     long master;

     master=usrptr->flags&MASTER;
     usrptr->flags&=~MASTER;
     rc=haskey(key);
     usrptr->flags|=master;
     return(rc);
}

char *
key_name(                          /* the key without "*" and "!"            */
char *key)
{
     while (*key == '*' || *key == '!') {
          key++;
     }
     return(key);
}

void
check_key(                         /* stop the server if it cannot be a key  */
char *key,
char *option)                      /*   the option it comes from             */
{
     if (strlen(key) && !keynam(key_name(key))) {
          fatalmsg("\nBad key initializing option %s",option);
     }
}
