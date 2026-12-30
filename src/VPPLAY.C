/***************************************************************************
 *   VPPLAY.C                                                              *
 *                                                                         *
 *   Progressive Video Poker (Soft Arts Ltd.): the game itself.  Bets,     *
 *   the deck, what a hand is worth, the jackpot and the player records.   *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"
#include "DATETIME.H"
#include "SFAVP.H"

void push_history(void);
int rank_hand(void);
#ifdef GCWINNT
void sort_cards(short *cards);
#else
void sort_cards(int *cards);
#endif

int EXPORT                         /* a user logs on                         */
vpslr(void)
{
     if (!WAS_CLIENT()) {
          if (!IS_CLIENT() && dsplom && has_key(acskey)) {
               setmbk(vpmb);
               prfmsg(LONMSG);
               outprf(usrnum);
          }
          curvpp(usrnum);
          clrvpp();
          newdeck();
          dfaSetBlk(vpdat);
          if (!dfaAcqEQ(plr,usaptr->userid,0)) {
               movmem(newvp(usaptr->userid),plr,sizeof(struct player));
          }
          dfaRstBlk();
     }
     return(0);
}

void EXPORT                        /* a user hangs up                        */
vphup(void)
{
     if (!WAS_CLIENT()) {
          curvpp(usrnum);
          updusr();
          clrvpp();
     }
}

struct session * EXPORT
othvpp(                            /* session of a channel                   */
int chan)
{
     return((struct session *)ptrblok(sessions,chan));
}

void EXPORT
curvpp(                            /* make a channel the present one         */
int chan)
{
     ses=othvpp(chan);
     plr=&ses->plr;
}

void EXPORT                        /* clear the present session              */
clrvpp(void)
{
     setmem(ses,sizeof(struct session),0);
}

int EXPORT                         /* too many players for this licence?     */
maxplr(void)
{
     FILE *fp;

     if ((fp=fopen("SFAVP.DBG","a+b")) != NULL) {
          fprintf(fp,"SFAVP.maxplr(): %s-%s [User %s] [maxnus=%d] "
                  "[nusers()=%d]\n",date_text(19),time_text(9),
                  usaptr->userid,regedition,nusers());
          fclose(fp);
     }
     if (regedition > 0 && nusers() >= regedition) {
          if ((fp=fopen("SFAVP.DBG","a+b")) != NULL) {
               fprintf(fp,"SFAVP.maxplr(): %s-%s [TRUE]\n",
                       date_text(19),time_text(9));
               fclose(fp);
          }
          prfmsg(PLRLIM);
          return(1);
     }
     if ((fp=fopen("SFAVP.DBG","a+b")) != NULL) {
          fprintf(fp,"SFAVP.maxplr(): %s-%s [FALSE]\n",
                  date_text(19),time_text(9));
          fclose(fp);
     }
     return(0);
}

int EXPORT                         /* others on line who have made a bet     */
nusers(void)
{
     int i;
     int count;

     count=0;
     for (i=0 ; i < nterms ; i++) {
          if (i != usrnum && !(usroff(i)->flags&NOHDWE) &&
              usroff(i)->usrcls == ACTUSR && othvpp(i)->state&ST_BET) {
               count++;
          }
     }
     return(count);
}

int EXPORT
betok(                             /* may he bet this?  Then it is his bet.  */
long bet)
{
     if (maxplr()) {
          return(0);
     }
     if (bet > 0L) {
          if (regdemo) {
               prfmsg(NOBDEM);
               return(0);
          }
          if (minbet == 0L) {
               prfmsg(NOBETS);
               return(0);
          }
          if (bet > maxbet || bet%minbet) {
               prfmsg(HLPBET,spr2("%ld",minbet),spr2("%ld",maxbet));
               return(0);
          }
          if (!otstcrd(usrnum,bet,!gbldbt)) {
               prfmsg(BETOOM);
               if (usaptr->creds < 0L) {
                    prfmsg(NEDEBT,spr2("%ld",usaptr->creds),
                           spr2("%ld",usrptr->cltptr->dbtlmt));
               }
               else {
                    prfmsg(NECRAV,spr2("%ld",usaptr->creds));
               }
               return(0);
          }
     }
     else {
          bet=0L;
     }
     plr->bet=bet;
     ses->state|=ST_BET;
     return(1);
}

void EXPORT                        /* begin a game, or go on after the       */
play(void)                         /*   question whether the bet is right    */
{
     char answer;
     long amount;

     if (ses->state&ST_CONFIRM) {
          chkdft(ses->dfltchr);
          bgncnc();
          answer=cncchr();
          if (answer != 'Y') {
               newdeck();
               ses->state&=~(ST_CONFIRM|ST_RESET|ST_JACKPOT|ST_DEALT);
               return;
          }
          ses->dfltchr='\0';
     }
     else {
          ses->state|=ST_DEALT;
          deal();
     }
     if (plr->bet > 0L) {
          if (!IS_CLIENT() && !IS_MASTER() && vrfybets > VERIFY_NO &&
              !(ses->state&ST_ASKED) && !has_key(exclconf)) {
               if (!(ses->state&ST_CONFIRM)) {
                    prfmsg(CONFIRMT,vrfybets == VERIFY_ONCE ?
                           "This will be your only warning.  " : "");
                    ses->dfltchr=getdft();
                    ses->state|=ST_CONFIRM;
                    btuinj(usrnum,CYCLE);
                    return;
               }
               ses->state&=~ST_CONFIRM;
               if (vrfybets == VERIFY_ONCE) {
                    ses->state|=ST_ASKED;
               }
          }
          odedcrd(usrnum,plr->bet,!gbldbt,1);
          plr->totbet+=plr->bet;
          ses->state&=~ST_JACKPOT;
          if (prgpot) {
               if (prgbrq == 0L || plr->bet >= prgbrq) {
                    ses->state|=ST_JACKPOT;
               }
               if (!brqinc || ses->state&ST_JACKPOT) {
                    amount=ctl->jackpot;
#ifdef GCWINNT
                    if (prgfix > 0L) {
                         amount+=prgfix;
                    }
                    else {
                         amount+=(plr->bet*prgpct+50)/100;
                    }
#else
                    amount+=prgfix > 0L ? prgfix :
                            (plr->bet*prgpct+50)/100;
#endif
                    if (amount > 0L) {
                         ctl->jackpot=amount;
                    }
               }
          }
          ctl->totbet+=plr->bet;
          ctl->games++;
          recevt(EVT_BET,plr->bet);
     }
}

void EXPORT                        /* a deck with the cards in order         */
newdeck(void)
{
     int i;

     for (i=0 ; i < DECKSIZ ; i++) {
          ses->deck[i]=i+1;
     }
     shuffle();
}

void EXPORT                        /* five new cards                         */
deal(void)
{
     int i;

     if (ses->cardsleft < 2*HANDSIZ) {
          shuffle();
     }
     for (i=0 ; i < HANDSIZ ; i++) {
          ses->hand[i]=dealcard();
     }
     redraw();
}

int EXPORT                         /* the next card of the deck              */
dealcard(void)
{
     return(ses->deck[--ses->cardsleft]);
}

void EXPORT
shuffle(void)
{
     int pass;
     int i;
     int card;
     int other;

     for (pass=0 ; pass < 3 ; pass++) {
          for (i=0 ; i < DECKSIZ ; i++) {
               card=ses->deck[i];
               other=rndint(i,DECKSIZ-1);
               ses->deck[i]=ses->deck[other];
               ses->deck[other]=card;
          }
     }
     ses->cardsleft=DECKSIZ;
}

long EXPORT                        /* what is in the jackpot now             */
jackpot(void)
{
#ifdef GCWINNT
     if (prgpot && ctl->jackpot > 0L) {
          return(ctl->jackpot);
     }
     return(0L);
#else
     return(prgpot && ctl->jackpot > 0L ? ctl->jackpot : 0L);
#endif
}

void EXPORT
recevt(                            /* write a bet or a win into the history  */
int event,                         /*   EVT_BET or EVT_WON                   */
long amount)
{
     struct game *g;

     g=plr->history;
     switch (event) {
     case EVT_BET:
          push_history();
          g->date=today();
          g->time=now();
          g->bet=amount;
          movmem(ses->hand,g->before,sizeof(g->before));
          break;
     case EVT_WON:
     default:
          g->won=amount;
          movmem(ses->hand,g->after,sizeof(g->after));
     }
     updusr();
     updctl();
}

void                               /* make room for a new game               */
push_history(void)
{
     movmem(&plr->history[0],&plr->history[1],
            (NHIST-1)*sizeof(struct game));
     setmem(&plr->history[0],sizeof(struct game),0);
}

void EXPORT                        /* write the present player's record      */
updusr(void)
{
     dfaSetBlk(vpdat);
     if (dfaAcqEQ(NULL,usaptr->userid,0)) {
          dfaUpdate(plr);
     }
     dfaRstBlk();
}

void EXPORT                        /* write the control record               */
updctl(void)
{
     dfaSetBlk(vpdat);
     if (dfaAcqEQ(NULL,ctlkey,0)) {
          dfaUpdate(ctl);
     }
     dfaRstBlk();
}

int EXPORT                         /* new cards for those he does not keep   */
drwcds(void)
{
     int i;
     int drawn;

     drawn=0;
     for (i=0 ; i < HANDSIZ ; i++) {
          if (ses->hand[i] < 0) {
               ses->hand[i]=-ses->hand[i];
          }
          else {
               ses->hand[i]=dealcard();
               drawn++;
          }
     }
     redraw();
     return(drawn);
}

int EXPORT                         /* end of the game: pay what he has won   */
ckhand(void)
{
     int hand;
     long won;
     long jack;

     jack=0L;
     won=0L;
     hand=rank_hand();
     if (plr->bet > 0L) {
          won=plr->bet*payoff[hand];
          if (hand == ROYAL && ses->state&ST_JACKPOT) {
               jack=jackpot();
               ctl->jackpot=prgisv;
               won+=jack;
          }
          ctl->totwon+=won;
          ctl->hands[hand]++;
          if (jack) {
               shocst("VIDEO POKER ROYAL JACKPOT","%s won %s credits!",
                      usaptr->userid,spr2("%ld",won));
               movmem(ctl->winner[0],ctl->winner[1],(NWINNERS-1)*UIDSIZ);
               movmem(&ctl->amount[0],&ctl->amount[1],
                      (NWINNERS-1)*sizeof(long));
#ifdef GCWINNT
               movmem(&ctl->windate[0],&ctl->windate[1],
                      (NWINNERS-1)*sizeof(short));
#else
               movmem(&ctl->windate[0],&ctl->windate[1],
                      (NWINNERS-1)*sizeof(int));
#endif
               movmem(usaptr->userid,ctl->winner[0],UIDSIZ);
               ctl->amount[0]=jack;
               ctl->windate[0]=date_today();
          }
          else if (won > 0L && won >= recamt) {
               shocst("VIDEO POKER WINNER","User-ID: %-29.29s   Credits: %s",
                      usaptr->userid,spr2("%ld",won));
          }
          plr->totwon+=won;
          recevt(EVT_WON,won);
          if (won > 0L) {
               crdusr(usaptr->userid,spr2("%ld",won),0,1);
          }
     }
     if (!IS_CLIENT()) {
          dspwin(hand,won,jack);
     }
     ses->state&=~ST_DEALT;
     return(hand);
}

int                                /* which of the NHANDS hands he has       */
rank_hand(void)
{
     int i;
     int run;
     int hand;
     int face;                     /* face of the first set of equal cards   */
     int count;                    /*   and how many                         */
     int count2;                   /* cards in the second set                */
     int flush;
     int straight;                 /* 2 = up to the ace                      */
#ifdef GCWINNT
     short cards[HANDSIZ];
#else
     int cards[HANDSIZ];
#endif

     movmem(ses->hand,cards,sizeof(cards));
     sort_cards(cards);
     hand=NOTHING;
     face=0;
     count=0;
     for (i=0 ; i < HANDSIZ-1 ; i++) {
          if (facev(cards[i]) == facev(cards[i+1])) {
               if (count++ == 0) {
                    face=facev(cards[i]);
               }
          }
          else if (count > 0) {
               break;
          }
     }
     switch (++count) {
     case 2:
          if (face == 1 || face >= 11) {
               hand=JACKS;
          }
          break;
     case 3:
          hand=THREE;
          break;
     case 4:
          hand=FOUR;
          break;
     }
     if (count == 2 || count == 3) {
          count2=0;
          for (i=0 ; i < HANDSIZ-1 ; i++) {
               if (facev(cards[i]) != face) {
                    if (facev(cards[i]) == facev(cards[i+1])) {
                         count2++;
                    }
                    else if (count2 > 0) {
                         break;
                    }
               }
          }
          switch (++count2) {
          case 2:
               if (count == 2) {
                    hand=TWOPAIR;
                    break;
               }
          case 3:
               hand=FULLHSE;
               break;
          }
     }
     straight=0;
     run=0;
     for (i=0 ; i < HANDSIZ-1 ; i++) {
          if (facev(cards[i])-1 == facev(cards[i+1])) {
               run++;
          }
          else {
               break;
          }
     }
     if (++run == HANDSIZ) {
          straight=1;
     }
     else if (run == HANDSIZ-1 && facev(cards[0]) == 13 &&
              facev(cards[HANDSIZ-1]) == 1) {
          straight=2;
     }
     if (hand < STRAIGHT && straight) {
          hand=STRAIGHT;
     }
     flush=0;
     run=0;
     for (i=0 ; i < HANDSIZ-1 ; i++) {
          if (suitv(cards[i]) == suitv(cards[i+1])) {
               run++;
          }
          else {
               break;
          }
     }
     if (++run == HANDSIZ) {
          flush=1;
          if (hand < FLUSH) {
               hand=FLUSH;
          }
     }
     if (straight && flush) {
          if (straight == 2) {
               hand=ROYAL;
          }
          else {
               hand=STRFLSH;
          }
     }
     return(hand);
}

void
#ifdef GCWINNT
sort_cards(                        /* by face, the highest first; an ace is  */
short *cards)                      /*   the lowest                           */
#else
sort_cards(                        /* by face, the highest first; an ace is  */
int *cards)                        /*   the lowest                           */
#endif
{
     int j;
     int i;
     int card;

     for (i=0 ; i < HANDSIZ ; i++) {
          for (j=i+1 ; j < HANDSIZ ; j++) {
               if (facev(cards[j]) > facev(cards[i])) {
                    card=cards[i];
                    cards[i]=cards[j];
                    cards[j]=card;
               }
          }
     }
}

int EXPORT
suitv(                             /* suit of a card, 1 to 4                 */
int card)
{
     int suit;

     suit=(card-1)/13+1;
     return(suit);
}

int EXPORT
facev(                             /* face of a card, 1 (ace) to 13          */
int card)
{
     int face;

     face=(card-1)%13+1;
     return(face);
}

int EXPORT
usrxst(                            /* get the record of a player (tmpplr)    */
char *userid)
{
     char name[UIDSIZ];

     stzcpy(name,userid,UIDSIZ);
     if (onsysn(name,1)) {
          movmem(othvpp(othusn),tmpplr,sizeof(struct player));
     }
     else {
          dfaSetBlk(vpdat);
          makhdl(name);
          if (!dfaAcqEQ(tmpplr,name,0)) {
               prfmsg(NUSINF,name);
               return(0);
          }
     }
     return(1);
}

struct player * EXPORT
newvp(                             /* make a record, or clear the old one    */
char *userid)
{
     int ansi;

     dfaSetBlk(vpdat);
     makhdl(userid);
     if (!dfaAcqEQ(tmpplr,userid,0)) {
          setmem(tmpplr,sizeof(struct player),0);
          movmem(userid,tmpplr->userid,UIDSIZ);
          tmpplr->options=OPT_NEW;
          dfaSetBlk(accbb);
          dfaAcqEQ(NULL,userid,0);
          ansi=((struct usracc *)accbb->data)->ansifl&ANSON;
          dfaRstBlk();
          if (ansi) {
               tmpplr->options|=OPT_IBM;
          }
          dfaInsert(tmpplr);
     }
     else {
          tmpplr->totbet=0L;
          tmpplr->totwon=0L;
          setmem(tmpplr->history,sizeof(tmpplr->history),0);
          tmpplr->cardback=0;
          tmpplr->bet=0L;
          dfaUpdate(tmpplr);
     }
     dfaRstBlk();
     return(tmpplr);
}

void EXPORT
vpreset(                           /* the record of a user on line was       */
int chan)                          /*   cleared: get it again and tell him   */
{
     struct saunam sau;

     dfaSetBlk(vpdat);
     prfmsg(VPRSET);
     if ((usroff(chan)->flags&ISGCSU) && !(usroff(chan)->flags&WSGCSU)) {
          dfaGetEQ(othvpp(chan),reqdata,0);
          if (qroom(chan,3)) {
               cnvd2s(spr2("sa=%s;u=%s;:Reset user","SFAVP",reqdata),&sau);
               client_text(prfbuf);
               senddpk(chan,"SFAVP",3,&sau,-1,prfbuf,NULL);
          }
     }
     else {
          dfaGetEQ(othvpp(chan),uacoff(chan)->userid,0);
          othusn=chan;
          injoth();
     }
     othvpp(chan)->state&=~(ST_BET|ST_DEALT|ST_JACKPOT|ST_RESET|ST_CONFIRM);
     clrprf();
     dfaRstBlk();
}
