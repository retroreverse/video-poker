
/***************************************************************************
 *   CLIENTXT.C                                                             *
 *                                                                          *
 *   Makes text ready for client programs: no ANSI codes, no indentation    *
 *   and no line ends within a paragraph.                                   *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
client_text(
char *text)
{
     stpans(text);
     trim_lines(text);
     join_lines(text);
}
