/***************************************************************************
 *   VPCS.C                                                                *
 *                                                                         *
 *   Progressive Video Poker (Soft Arts Ltd.): the Client/Server side.     *
 *   Answers the requests ("dynapaks") of the client program SFAVP102.EXE. *
 ***************************************************************************/

#include "HOST.H"
#ifndef GCWINNT
#include <stddef.h>
#endif
#include "SFALIB.H"
#include "DATETIME.H"
#include "SFAVP.H"

/*--- what goes over the line; the texts at the end are of any length -----*/

struct gamepkt {                   /* "sau:deal", both ways                  */
     long jackpot;                 /* +00  the jackpot                       */
     long credits;                 /* +04  his credits; from the client, bet */
#ifdef GCWINNT
     short hand;                   /* +08  the hand he has at the end        */
     short cards[HANDSIZ];         /* +0A  cards; from the client, 1 = keep  */
#else
     int hand;                     /* +08  the hand he has at the end        */
     int cards[HANDSIZ];           /* +0A  cards; from the client, 1 = keep  */
#endif
};

struct loadpkt {                   /* "sau:load"                             */
     long odds[NHANDS];            /* +00                                    */
     long minbet;                  /* +28                                    */
     long maxbet;                  /* +2C                                    */
     long prgbrq;                  /* +30                                    */
     long jackpot;                 /* +34                                    */
     long credits;                 /* +38                                    */
     long bet;                     /* +3C                                    */
#ifdef GCWINNT
     short rights;                 /* +40  RT_ flags                         */
     short cardback;               /* +42                                    */
     short payoff[NHANDS];         /* +44                                    */
     short options;                /* +58  OPT_ flags                        */
     short spare;                  /* +5A                                    */
#else
     int rights;                   /* +40  RT_ flags                         */
     int cardback;                 /* +42                                    */
     int payoff[NHANDS];           /* +44                                    */
     int options;                  /* +58  OPT_ flags                        */
     int spare;                    /* +5A                                    */
#endif
     char text[1];                 /* +5C  module and hands, with tabs       */
};

#define RT_MASTER 1                /* is a Sysop                             */
#define RT_PLAY   2                /* has the key ACSKEY                     */
#define RT_CLIENT 4                /* has the key AGTKEY                     */

struct statpkt {                   /* "sau:stats"                            */
     double windate;               /* +00  last jackpot                      */
     long amount;                  /* +08                                    */
     long games;                   /* +0C                                    */
     long average;                 /* +10  average bet                       */
     long totbet;                  /* +14                                    */
     long totwon;                  /* +18                                    */
     long jackpot;                 /* +1C                                    */
     long profit;                  /* +20                                    */
#ifdef GCWINNT
     double percent;               /* +28                                    */
     long hands[NHANDS];           /* +30                                    */
     char winner[1];               /* +58                                    */
#else
     double percent;               /* +24                                    */
     long hands[NHANDS];           /* +2C                                    */
     char winner[UIDSIZ+1];        /* +54                                    */
#endif
};

struct winpkt {                    /* "sau:winners"                          */
     double windate[NWINNERS];     /* +00                                    */
     long amount[NWINNERS];        /* +18                                    */
     char text[1];                 /* +24  the names, a tab before each      */
};

struct gameitem {
     double when;                  /* +00                                    */
#ifdef GCWINNT
     short before[HANDSIZ];        /* +08                                    */
     short after[HANDSIZ];         /* +12                                    */
#else
     int before[HANDSIZ];          /* +08                                    */
     int after[HANDSIZ];           /* +12                                    */
#endif
     long bet;                     /* +1C                                    */
     long won;                     /* +20                                    */
};

struct userpkt {                   /* "sau:user"                             */
     long totbet;                  /* +00                                    */
     long totwon;                  /* +04                                    */
     struct gameitem history[NHIST]; /* +08                                  */
#ifdef GCWINNT
     char userid[1];               /* +D0                                    */
};

/*--- the fields of two of them, for the server to convert ---------------*/

struct flddef statfda[]={          /* struct statpkt                         */
     {CVTFLD_VBDATE,1,fldoff(statpkt,windate),NULL},
     {CVTFLD_LONG,7,fldoff(statpkt,amount),NULL},
     {CVTFLD_DOUBLE,1,fldoff(statpkt,percent),NULL},
     {CVTFLD_LONG,NHANDS,fldoff(statpkt,hands),NULL},
     {CVTFLD_END,0,0,NULL}
};

struct flddef gamefda[]={          /* struct gameitem                        */
     {CVTFLD_VBDATE,1,fldoff(gameitem,when),NULL},
     {CVTFLD_SHORT,2*HANDSIZ,fldoff(gameitem,before),NULL},
     {CVTFLD_LONG,2,fldoff(gameitem,bet),NULL},
     {CVTFLD_END,0,0,NULL}
};

struct flddef userfda[]={          /* struct userpkt                         */
     {CVTFLD_LONG,2,fldoff(userpkt,totbet),NULL},
     {CVTFLD_STRUCT,NHIST,fldoff(userpkt,history),gamefda},
     {CVTFLD_CHAR,0,fldoff(userpkt,userid),NULL},
     {CVTFLD_END,0,0,NULL}
#else
     char userid[1];               /* +BC                                    */
#endif
};

/* answers of the two handlers */
#define RQ_REJECT  0               /* not for this module                    */
#define RQ_DATA    1               /* the reply starts with this byte        */
#define RQ_MESSAGE 9               /*   or this one: prfbuf has a message    */
#define RQ_PLAIN   (-1)            /* the reply is data and nothing else     */

void cs_connect(void);
void cs_session(void);
int EXPORT hdlread(void);
void send_statistics(void);
int send_winners(void);
int EXPORT hdlwrite(void);
int send_player(char *userid);
int do_deal(struct gamepkt *request);
void finish_game(struct gamepkt *request);
void send_hand(int hand);
int send_setup(void);

#ifndef GCWINNT
#ifdef WG12
#define ON_ABORT abort             /* (sic) that is the C library's abort(), */
#else                              /*   not the empty one of AGENT.C         */
#define ON_ABORT agent_abort
#endif

#endif
struct agent vpagent={
#ifdef GCWINNT
     "SFAVP",agent_read,agent_write,agent_done,abort
#else
     "SFAVP",agent_read,agent_write,agent_done,ON_ABORT
#endif
};
char *agtkey;                      /* AGTKEY: key needed for the client      */

void EXPORT
initcs(void)
{
     register_agent(&vpagent);
     agtkey=stgopt(AGTKEY);
     check_key(agtkey,"AGTKEY");
     hook_connect(cs_connect);
     hook_disconnect(vphup);
}

void                               /* a client connects                      */
cs_connect(void)
{
     vpslr();
}

void                               /* use the session of the present user    */
cs_session(void)
{
     setmbk(vpmb);
     curvpp(usrnum);
#ifdef GCWINNT
     rspfda=NULL;
#endif
}

int EXPORT                         /* a client asks for something            */
hdlread(void)
{
     if (stdchk(agtkey)) {
          cs_session();
          if (sameas("sau:load",reqname)) {
               return(send_setup());
          }
          if (ses->state&ST_CLIENT) {
               if (sameas("sau:unload",reqname)) {
                    return(RQ_PLAIN);
               }
               if (sameas("sau:crdavl",reqname)) {
                    *(long *)rsptmp=usaptr->creds;
                    rspdata=rsptmp;
                    rsplen=sizeof(long);
                    return(RQ_PLAIN);
               }
               if (sameas("sau:winners",reqname)) {
                    return(send_winners());
               }
               if (sameas("sau:clrvfy",reqname)) {
                    ses->state&=~(ST_CONFIRM|ST_ASKED);
                    return(RQ_PLAIN);
               }
               if (IS_MASTER() && sameas("sau:stats",reqname)) {
                    send_statistics();
                    return(RQ_DATA);
               }
               if (sameas("sau:curjck",reqname)) {
                    *(long *)rsptmp=ctl->jackpot;
                    rspdata=rsptmp;
                    rsplen=sizeof(long);
                    return(RQ_PLAIN);
               }
          }
     }
     return(RQ_REJECT);
}

void
send_statistics(void)
{
     struct statpkt *p;

     p=(struct statpkt *)rsptmp;
#ifdef GCWINNT
     setmem(p,sizeof(struct statpkt)+UIDSIZ,0);
#else
     setmem(p,sizeof(struct statpkt),0);
#endif
     strcpy(p->winner,ctl->winner[0]);
     if (ctl->windate[0] > 0 && is_date(format_date(1,ctl->windate[0]))) {
          p->windate=d2vdat(ctl->windate[0],0);
     }
     p->amount=ctl->amount[0];
     if (ctl->totbet > 0L) {
          p->average=ctl->totbet/ctl->games;
          p->profit=ctl->totbet-ctl->totwon;
          p->percent=(double)p->profit/(double)ctl->totbet*100.0;
     }
     p->games=ctl->games;
     p->totbet=ctl->totbet;
     p->totwon=ctl->totwon;
     p->jackpot=jackpot();
     movmem(ctl->hands,p->hands,sizeof(p->hands));
     rspdata=rsptmp;
#ifdef GCWINNT
     rsplen=strlen(p->winner)+(sizeof(struct statpkt)-1);
     rspfda=statfda;
#else
     rsplen=strlen(p->winner)+offsetof(struct statpkt,winner);
#endif
}

int
send_winners(void)
{
     int i;
     int length;
     struct winpkt *p;

     if (ctl->winner[0][0]) {
          p=(struct winpkt *)rsptmp;
          setmem(p,sizeof(struct winpkt),0);
          for (i=0 ; i < NWINNERS ; i++) {
               if (ctl->windate[i] > 0 &&
                   is_date(format_date(1,ctl->windate[i]))) {
                    p->amount[i]=ctl->amount[i];
                    p->windate[i]=d2vdat(ctl->windate[i],0);
                    prf("\t%s",ctl->winner[i]);
               }
          }
          movmem(prfbuf,p->text,length=strlen(prfbuf));
          rspdata=rsptmp;
#ifdef GCWINNT
          rsplen=length+(sizeof(struct winpkt)-1);
#else
          rsplen=length+offsetof(struct winpkt,text);
#endif
          return(RQ_DATA);
     }
     prfmsg(NOPJPW);
     return(RQ_MESSAGE);
}

int EXPORT                         /* a client sends something               */
hdlwrite(void)
{
     long amount;
     char userid[UIDSIZ];
     int chan;

     if (stdchk(agtkey)) {
          cs_session();
          if (sameas("sau:cardback",reqname)) {
               plr->cardback=*(int *)reqdata;
               return(RQ_PLAIN);
          }
          if (sameas("sau:flags",reqname)) {
               plr->options=*(int *)reqdata;
               return(RQ_PLAIN);
          }
          if (sameas("sau:deal",reqname)) {
               return(do_deal((struct gamepkt *)reqdata));
          }
          if (IS_MASTER() && sameas("sau:user",reqname)) {
               return(send_player(reqdata));
          }
          if (sameas("sau:resetuser",reqname)&IS_MASTER()) {
               stzcpy(userid,reqdata,UIDSIZ);
               newvp(userid);
               chan=find_user(userid);
               if (chan != -1) {
                    vpreset(chan);
               }
               prf(spr2("%s",userid));
               return(RQ_DATA);
          }
          if (sameas("sau:rstjck",reqname)&IS_MASTER()) {
               amount=*(long *)reqdata;
               ctl->jackpot=amount;
               prfmsg(JCKISSET,spr2("%ld",amount));
               client_text(prfbuf);
               return(RQ_PLAIN);
          }
     }
     return(RQ_REJECT);
}

int
send_player(
char *userid)
{
     int i;
     struct game *g;
     struct userpkt *p;

     if (usrxst(userid)) {
          p=(struct userpkt *)rsptmp;
          setmem(p,sizeof(struct userpkt),0);
          p->totbet=tmpplr->totbet;
          p->totwon=tmpplr->totwon;
          for (i=0 ; i < NHIST ; i++) {
               g=&tmpplr->history[i];
               if (g->date > 0 && is_date(format_date(1,g->date))) {
                    p->history[i].when=d2vdat(g->date,g->time);
                    movmem(g->before,p->history[i].before,sizeof(g->before));
                    movmem(g->after,p->history[i].after,sizeof(g->after));
                    p->history[i].bet=g->bet;
                    p->history[i].won=g->won;
               }
          }
          strcpy(p->userid,tmpplr->userid);
          rspdata=rsptmp;
#ifdef GCWINNT
          rsplen=strlen(p->userid)+(sizeof(struct userpkt)-1);
          rspfda=userfda;
#else
          rsplen=strlen(p->userid)+offsetof(struct userpkt,userid);
#endif
          return(RQ_DATA);
     }
     return(RQ_MESSAGE);
}

int
do_deal(                           /* begin a game, or draw and end it       */
struct gamepkt *request)
{
     if (ses->state&ST_DEALT) {
          finish_game(request);
          return(RQ_DATA);
     }
     else if (plr->bet > 0L && !IS_MASTER() && vrfybets > VERIFY_NO &&
              !has_key(exclconf) && !(ses->state&ST_ASKED) &&
              !(ses->state&ST_CONFIRM)) {
          ses->state|=ST_CONFIRM;
          prfmsg(CONFIRMC,vrfybets == VERIFY_ONCE ?
                 "This will be your only confirmation.  " : "");
          prf("\tCHKBET");
          if (vrfybets == VERIFY_ONCE) {
               ses->state|=ST_ASKED;
          }
          return(RQ_DATA);
     }
     else if (betok(request->credits)) {
          ses->state&=~ST_CONFIRM;
          play();
          send_hand(NOTHING);
          return(RQ_DATA);
     }
     else {
          ses->state&=~ST_CONFIRM;
          return(RQ_MESSAGE);
     }
}

void
finish_game(
struct gamepkt *request)
{
     int i;

     for (i=0 ; i < HANDSIZ ; i++) {
          if (request->cards[i]) {
               ses->hand[i]=-ses->hand[i];
          }
     }
     drwcds();
     send_hand(ckhand());
}

void
send_hand(
int hand)
{
     struct gamepkt *p;

     p=(struct gamepkt *)rsptmp;
     p->hand=hand;
     p->jackpot=jackpot();
     p->credits=usaptr->creds;
     movmem(ses->hand,p->cards,sizeof(p->cards));
     rspdata=rsptmp;
     rsplen=sizeof(struct gamepkt);
}

int                                /* all the client needs to start with     */
send_setup(void)
{
     int i;
     int length;
     struct loadpkt *p;

     p=(struct loadpkt *)rsptmp;
     setmem(p,sizeof(struct loadpkt),0);
     if (IS_MASTER()) {
          p->rights|=RT_MASTER;
     }
     if (has_key(acskey)) {
          p->rights|=RT_PLAY;
     }
     if (has_key(agtkey)) {
          p->rights|=RT_CLIENT;
     }
     p->cardback=plr->cardback;
     p->minbet=minbet;
     p->maxbet=maxbet;
     p->prgbrq=prgbrq;
     p->jackpot=jackpot();
     p->credits=usaptr->creds;
     if (minbet > 0L) {
          p->bet=plr->bet;
     }
     p->options=plr->options;
     clrprf();
     prf(module[modstt]->descrp);
     for (i=0 ; i < NHANDS ; i++) {
          p->payoff[i]=payoff[i];
          p->odds[i]=odds[i];
          prf("\t%s",handname[i]);
     }
     movmem(prfbuf,p->text,length=strlen(prfbuf));
     rspdata=rsptmp;
#ifdef GCWINNT
     rsplen=length+(sizeof(struct loadpkt)-1);
#else
     rsplen=length+offsetof(struct loadpkt,text);
#endif
     ses->state&=~ST_DEALT;
     ses->state|=ST_CLIENT;
     return(RQ_DATA);
}
