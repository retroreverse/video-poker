/***************************************************************************
 *   SFAVP.C                                                               *
 *                                                                         *
 *   Progressive Video Poker (Soft Arts Ltd.): start-up, the global        *
 *   command, the Sysop's commands and everything that is shown.           *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"
#include "DATETIME.H"
#include "SFAVP.H"

int vp_sttrou(void);
int vp_global(void);
int vp_command(void);
void reset_jackpot(void);
void reset_player(void);
void show_player(void);
#ifdef GCWINNT
char *hand_text(short *cards);
#else
char *hand_text(int *cards);
#endif
void show_payoffs(void);
void show_winners(void);
void show_statistics(void);
int is_number(char *s);
void show_help(void);
void swap_symbols(void);
char *card_text(int pos);
int keep_cards(void);
void show_reminder(void);
void vp_dlarou(char *userid);
char *txv_name(void);
char *txv_global(void);
char *txv_cards(void);
char *txv_jackpot(void);
void vp_finrou(void);
void EXPORT init__sfavp(void);
#ifndef GCWINNT

#define SHOW_GAMES 1               /* show_player(): with his last games     */
#endif

/*--- the module's data ---------------------------------------------------*/

char mdfname[]="SFAVP.MDF";
char ctlkey[]="@key";
struct module vpmod={
     "",vpslr,vp_sttrou,dfsthn,NULL,NULL,vphup,NULL,vp_dlarou,vp_finrou
};
char *handname[NHANDS]={
     "Nothing","Jacks or better","Two Pair","Three of a Kind","Straight",
     "Flush","Full House","Four of a Kind","Straight Flush","Royal Flush"
};
char suits[]=" HDCS";              /* by suit, from 1                        */
char ibmsuits[]={' ',3,4,5,6,0};   /*   the same as IBM symbols              */
char faces[]=" A23456789TJQK";     /* by face, from 1                        */
char dftword[]="VP";               /* the global command if none is set      */
long odds[NHANDS]={0,5,8,14,85,93,91,445,12000,50000L};
int regmsgs[]={ACTCOD,0};

char *hostname;
int modstt;
int dsplom;
int gbldbt;
int prgpot;
int prgpct;
int brqinc;
int vrfybets;
#ifdef GCWINNT
short payoff[NHANDS];
#else
int payoff[NHANDS];
#endif
long minbet;
long maxbet;
long recamt;
long prgisv;
long prgbrq;
long prgfix;
char *acskey;
char *exclconf;
struct control *ctl;
struct player *plr;
struct player *tmpplr;
void *sessions;
struct session *ses;
HMCVFILE vpmb;
DFAFILE *vpdat;
char *globword;

void EXPORT                        /* the module's entry point               */
init__sfavp(void)
{
     int i;

     hostname=HOSTNAME;
     vpmb=regcheck("SFAVP",regmsgs,1);
     stzcpy(vpmod.descrp,gmdnam(mdfname),MNMSIZ);
     modstt=register_module(&vpmod);
     register_textvar("SFAVP_MODNAM",txv_name);
     register_textvar("SFAVP_GLOBAL",txv_global);
     register_textvar("SFAVP_NCARDS",txv_cards);
     register_textvar("SFAVP_JCKPOT",txv_jackpot);
     globword=stgopt(VPGLOBAL);
     if (sameas(globword,"")) {
          strcpy(globword=alcrsz(globword,1,sizeof(dftword)),dftword);
     }
     recamt=lngopt(RECAMT,0L,MAXCRED);
     dsplom=ynopt(DSPLOM);
     gbldbt=ynopt(GBLDBT);
     acskey=stgopt(ACSKEY);
     check_key(acskey,"ACSKEY");
     prgpot=0;
     prgpct=0;
     prgisv=0L;
     prgfix=0L;
     prgbrq=0L;
     minbet=0L;
     maxbet=0L;
     if (!regdemo) {
          if ((minbet=lngopt(MINBET,0L,MAXCRED)) > 0L) {
               if ((maxbet=lngopt(MAXBET,0L,MAXCRED))%minbet != 0L) {
                    fatalmsg("Invalid MAXBET option");
               }
               if ((prgpot=ynopt(PRGPOT)) != 0) {
                    prgisv=lngopt(PRGISV,0L,MAXCRED);
                    prgbrq=lngopt(PRGBRQ,0L,MAXCRED);
                    if ((prgfix=lngopt(PRGFIX,0L,MAXCRED)) == 0L) {
                         prgpct=numopt(PRGPCT,0,100);
                    }
               }
          }
     }
     vrfybets=max(tokopt(VRFYBETS,"NO","ALWAYS","ONCE",NULL)-1,0);
     exclconf=stgopt(EXCLCONF);
     brqinc=ynopt(BRQINC);
     payoff[NOTHING]=0;
     for (i=1 ; i < NHANDS ; i++) {
          payoff[i]=numopt(PAYOFF1-1+i,0,5000);
     }
     ctl=(struct control *)alczer(sizeof(struct control));
     vpdat=dfaOpen("SFAVP.DAT",sizeof(struct player),NULL);
     if (!dfaAcqEQ(ctl,ctlkey,0)) {
          stzcpy(ctl->userid,ctlkey,UIDSIZ);
          ctl->jackpot=prgisv;
          dfaInsert(ctl);
     }
     sessions=alcblok(nterms,sizeof(struct session));
     for (i=0 ; i < nterms ; i++) {
          setmem(ptrblok(sessions,i),sizeof(struct session),0);
     }
     tmpplr=(struct player *)alczer(sizeof(struct player));
     globalcmd(vp_global);
     initcs();
     show_product_line(module[modstt]->descrp);
}

static void
show_copyright(void)
{
     prfmsg(COPYRT,reglabel(),YEAR(date_today()));
}

int                                /* chosen from a menu: tell how to play   */
vp_sttrou(void)
{
     setmbk(vpmb);
     if (has_key(acskey)) {
          show_copyright();
          prfmsg(PLAYVPK);
     }
     else {
          prfmsg(UNOACS);
     }
     outprf(usrnum);
     rstmbk();
     return(0);
}

int                                /* every line a user types comes here     */
vp_global(void)
{
     int rc;

     if (has_key(acskey) && is_active(usrnum) && !(usrptr->flags&INJOIP)) {
          bgncnc();
          setmbk(vpmb);
          curvpp(usrnum);
          if ((rc=vp_command()) != 0) {
               rstmbk();
               return(rc);
          }
          rstmbk();
          parsin();
     }
     return(0);
}

int                                /* 0 = not for this module                */
vp_command(void)
{
     if (ses->state&ST_CONFIRM) {
          play();
     }
     else if (ses->state&ST_DEALT) {
          if (morcnc()) {
               if (sameas(nxtcmd,"S")) {
                    swap_symbols();
               }
               else if (sameas(nxtcmd,"R")) {
                    redraw();
               }
               else if (keep_cards()) {
                    ckhand();
               }
          }
     }
     else if (ses->state&ST_RESET) {
          reset_player();
     }
     else if (ses->state&ST_NEWJACK) {
          reset_jackpot();
     }
     else if (sameas(cncwrd(),globword)) {
          if (morcnc()) {
               if (sameas(nxtcmd,"?")) {
                    show_help();
               }
               else if (sameas(nxtcmd,"P")) {
                    show_payoffs();
               }
               else if (sameas(nxtcmd,"J")) {
                    show_winners();
               }
               else if (is_number(nxtcmd)) {
                    if (betok(atol(nxtcmd))) {
                         play();
                    }
               }
               else if (IS_MASTER() && sameas(nxtcmd,"S")) {
                    show_statistics();
               }
               else if (IS_MASTER() && next_word("U") && morcnc()) {
                    show_player();
               }
               else if (IS_MASTER() && next_word("R") && morcnc()) {
                    reset_player();
               }
               else if (IS_MASTER() && next_word("P") && morcnc() &&
                        alldgs(nxtcmd)) {
                    reset_jackpot();
               }
               else {
                    prfmsg(INVCMD);
                    show_help();
               }
          }
          else if (ses->state&ST_BET) {
               if (betok(plr->bet)) {
                    play();
               }
          }
          else {
               show_help();
          }
     }
     else {
          return(0);
     }
     switch (ses->state&(ST_DEALT|ST_RESET|ST_NEWJACK)) {
#ifndef GCWINNT
     default:
          outprf(usrnum);
          return(1);
#endif
     case ST_DEALT:
          if (!(ses->state&ST_CONFIRM)) {
               prfmsg(CRDNOS);
          }
     case ST_RESET:
     case ST_NEWJACK:
          return(-2);
#ifdef GCWINNT
     default:
          outprf(usrnum);
          return(1);
#endif
     }
}

void                               /* Sysop: give the jackpot a new value    */
reset_jackpot(void)
{
     char answer;
     long amount;

     if (ses->state&ST_NEWJACK) {
          chkdft(ses->dfltchr);
          bgncnc();
          answer=cncchr();
          if (answer == 'Y') {
               ctl->jackpot=ses->newjackpot;
               updctl();
               prfmsg(JCKISSET,spr2("%ld",ses->newjackpot));
          }
          ses->state&=~ST_NEWJACK;
          ses->dfltchr='\0';
     }
     else if ((amount=cnclon()) >= 0L && amount < MAXCRED-1) {
          prfmsg(JCKRESET,spr2("%ld",amount));
          ses->newjackpot=amount;
          ses->dfltchr=getdft();
          ses->state|=ST_NEWJACK;
     }
     else {
          prfmsg(JCKVALUE);
     }
}

void                               /* Sysop: clear the record of a player    */
reset_player(void)
{
     char answer;
     char userid[UIDSIZ];
     int chan;

     if (ses->state&ST_RESET) {
          chkdft(ses->dfltchr);
          bgncnc();
          answer=cncchr();
          if (answer == 'Y') {
               newvp(ses->resetid);
               chan=find_user(ses->resetid);
               if (chan != -1) {
                    vpreset(chan);
               }
               prfmsg(USERRSET,ses->resetid);
          }
          ses->state&=~ST_RESET;
          ses->dfltchr='\0';
     }
     else {
          stzcpy(userid,cncall(),UIDSIZ);
          dfaSetBlk(accbb);
          if (dfaQueryEQ(userid,0)) {
               stzcpy(ses->resetid,userid,UIDSIZ);
               prfmsg(RSETUSER,userid);
               ses->dfltchr=getdft();
               ses->state|=ST_RESET;
          }
          else {
               dfaRstBlk();
               prfmsg(NOSUSER,userid);
          }
          dfaRstBlk();
     }
}

void                               /* Sysop: totals and last games of a user */
show_player(void)
{
     int i;
     struct game *g;

     if (usrxst(cncuid())) {
          show_copyright();
          prfmsg(USRINF,tmpplr->userid,spr2("%ld",tmpplr->totbet),
                 spr2("%ld",tmpplr->totwon),
                 spr2("%ld",tmpplr->totwon-tmpplr->totbet));
#ifdef GCWINNT
          for (i=0 ; i < NHIST ; i++) {
#else
          for (i=0 ; i < NHIST && SHOW_GAMES ; i++) {
#endif
               g=&tmpplr->history[i];
               if (g->before[0] == 0) {
                    break;
               }
               if (i == 0) {
                    prfmsg(HISTHDR);
               }
               prfmsg(HSTLIN,format_date(10,g->date),format_time(0,g->time),
                      hand_text(g->before),hand_text(g->after),
                      spr2("%ld",g->bet),spr2("%ld",g->won));
          }
     }
}

char *                             /* a hand as text: "AH TD 9C 9S 2H"       */
#ifdef GCWINNT
hand_text(
short *cards)
#else
hand_text(
int *cards)
#endif
{
     char *s;
     int i;
     int card;

     if (cards[0] > 0) {
          s=blank_text(HANDSIZ*3);
          for (i=0 ; i < HANDSIZ ; i++) {
               card=cards[i];
               if (i > 0) {
                    strcat(s," ");
               }
               strcat(s,spr2("%c%c",faces[facev(card)],suits[suitv(card)]));
          }
     }
     else {
          s="- Incomplete -";
     }
     return(s);
}

void                               /* what each hand pays                    */
show_payoffs(void)
{
     int i;

     show_copyright();
     prfmsg(PODHDR);
     for (i=ROYAL ; i > NOTHING ; i--) {
          prfmsg(PODLIN,handname[i],spr2("%ld",odds[i]),payoff[i]);
          if (i == ROYAL && jackpot()) {
               prfmsg(PODRFJ,spr2("%ld",jackpot()));
          }
          else {
               prf("\r");
          }
     }
     show_reminder();
}

void                               /* the last winners of the jackpot        */
show_winners(void)
{
     int i;

     if (ctl->winner[0][0]) {
          show_copyright();
          prfmsg(PJWHDR);
          for (i=0 ; i < NWINNERS ; i++) {
               if (ctl->winner[i][0]) {
                    prfmsg(PJWLIN,ctl->winner[i],format_date(1,ctl->windate[i]),
                           spr2("%ld",ctl->amount[i]));
               }
          }
     }
     else {
          prfmsg(NOPJPW);
     }
}

void                               /* Sysop: totals of the whole game        */
show_statistics(void)
{
     long profit;
     long average;
     double percent;

     show_copyright();
     prfmsg(STSHDR);
     if (ctl->winner[0][0]) {
          prfmsg(LSTJPW,ctl->winner[0],format_date(1,ctl->windate[0]),
                 spr2("%ld",ctl->amount[0]));
     }
     if (ctl->totbet > 0L) {
          average=ctl->totbet/ctl->games;
          profit=ctl->totbet-ctl->totwon;
          percent=(double)profit/(double)ctl->totbet*100.0;
     }
     else {
          average=0L;
          profit=0L;
          percent=0.0;
     }
     prfmsg(SYSTAT2,spr2("%ld",ctl->games),spr2("%ld",average),
            spr2("%ld",jackpot()),spr2("%ld",ctl->totbet),
            spr2("%ld",ctl->totwon),spr2("%ld",profit),spr2("%.2f",percent),
            spr2("%ld",ctl->hands[NOTHING]),spr2("%ld",ctl->hands[JACKS]),
            spr2("%ld",ctl->hands[TWOPAIR]),spr2("%ld",ctl->hands[THREE]),
            spr2("%ld",ctl->hands[STRAIGHT]),spr2("%ld",ctl->hands[FLUSH]),
            spr2("%ld",ctl->hands[FULLHSE]),spr2("%ld",ctl->hands[FOUR]),
            spr2("%ld",ctl->hands[STRFLSH]),spr2("%ld",ctl->hands[ROYAL]));
}

int
is_number(                         /* nothing but digits, and at least one?  */
char *s)
{
     if (*s == '\0') {
          return(0);
     }
     while (*s) {
          if (!isdigit(*s)) {
               return(0);
          }
          s++;
     }
     return(1);
}

void
show_help(void)
{
     show_copyright();
     prfmsg(VPHELP,reglabel(),YEAR(date_today()));
     if (IS_MASTER()) {
          prfmsg(VPHLPAC);
     }
     if (minbet == 0L) {
          prfmsg(VPHELPBA);
     }
     else if (maxbet == minbet) {
          prfmsg(VPHELPCA,spr2("%ld",minbet));
     }
     else {
          prfmsg(VPHELPDA,spr2("%ld",minbet),spr2("%ld",maxbet));
          if (ses->state&ST_BET) {
               prfmsg(VPHELPEA);
          }
     }
     prf("\r");
     show_reminder();
}

void                               /* IBM suit symbols on or off             */
swap_symbols(void)
{
     if (plr->options&OPT_IBM) {
          plr->options&=~OPT_IBM;
     }
     else {
          plr->options|=OPT_IBM;
     }
     redraw();
}

void EXPORT                        /* show the cards; the client draws its   */
redraw(void)                       /*   own                                  */
{
     if (!IS_CLIENT()) {
          show_copyright();
          prfmsg(CRDHDR,spr2("%ld",plr->bet));
          prfmsg(plr->options&OPT_IBM ? IBMCDS : ASCCDS,
                 card_text(1),card_text(2),card_text(3),card_text(4),
                 card_text(5),card_text(-1),card_text(-2),card_text(-3),
                 card_text(-4),card_text(-5));
          if (ses->state&ST_DEALT) {
               prfmsg(CRDFTR);
               if (ses->state&ST_JACKPOT) {
                    prfmsg(PRGPAY,spr2("%ld",
                           plr->bet*payoff[ROYAL]+jackpot()));
               }
          }
     }
}

char *                             /* corner of a card, in color: 1 to 5 the */
card_text(                         /*   upper left ones, -1 to -5 the lower  */
int pos)                           /*   right ones                           */
{
     char facechr;
     char suitchr;
     int card;
     int face;
     int suit;
     int color;

     card=ses->hand[abs(pos)-1];
     face=facev(card);
     if ((suit=suitv(card)) == 1 || suit == 2) {
          color=31;
     }
     else {
          color=30;
     }
     facechr=faces[face];
     suitchr=plr->options&OPT_IBM ? ibmsuits[suit] : suits[suit];
     if (pos < 0) {
          if (facechr == 'T') {
               return(spr2("\33[%dm%c10",color,suitchr));
          }
          return(spr2(" \33[%dm%c%c",color,suitchr,facechr));
     }
     if (facechr == 'T') {
          return(spr2("\33[%dm10%c",color,suitchr));
     }
     return(spr2("\33[%dm%c%c ",color,facechr,suitchr));
}

int                                /* takes the numbers of the cards to keep */
keep_cards(void)                   /*   ("0" = none) and draws the others    */
{
     int i;

     if (!sameas(nxtcmd,"0")) {
          while (morcnc()) {
               i=cncchr()-'1';
               if (i < 0 || i > HANDSIZ-1 || ses->hand[i] < 0) {
                    for (i=0 ; i < HANDSIZ ; i++) {
                         ses->hand[i]=abs(ses->hand[i]);
                    }
                    prfmsg(HLPHLD);
                    return(0);
               }
               ses->hand[i]=-ses->hand[i];
          }
     }
     drwcds();
     return(1);
}

void EXPORT
dspwin(                            /* tell the player how the game ended     */
int hand,                          /*   the hand he got                      */
long won,                          /*   credits he won                       */
long jack)                         /*   the jackpot, if it is part of them   */
{
     if (hand > NOTHING) {
          prfmsg(SHOWIN,handname[hand]);
          if (won > 0L) {
               if (jack) {
                    prfmsg(ROYWIN,spr2("%ld",won));
               }
               else if (payoff[hand] == 1) {
                    prfmsg(BETBCK);
               }
               else {
                    prfmsg(YOUWON,spr2("%ld",won));
               }
          }
          else if (payoff[hand] == 1) {
               prfmsg(WLDBCK);
          }
          else {
               prfmsg(WLDWON,payoff[hand]);
          }
     }
     else {
          prfmsg(ULOST);
     }
     prfmsg(TYPEVP);
     show_reminder();
}

void                               /* what it takes to win the jackpot       */
show_reminder(void)
{
     if (jackpot() && prgbrq > 0L) {
          prfmsg(REMIND,spr2("%ld",prgbrq));
     }
}

void
vp_dlarou(                         /* an account is deleted                  */
char *userid)
{
     dfaSetBlk(vpdat);
     while (dfaAcqEQ(NULL,userid,0)) {
          dfaDelete();
     }
}

char *                             /* text variables, for other modules      */
txv_name(void)
{
     return(vpmod.descrp);
}

char *
txv_global(void)
{
     return(globword);
}

char *
txv_cards(void)
{
     return(spr2("%d",HANDSIZ));
}

char *
txv_jackpot(void)
{
     long amount;

     amount=jackpot();
     if (amount > 0L) {
          return(spr2("%ld",amount));
     }
     return("");
}

void                               /* the server goes down                   */
vp_finrou(void)
{
     updctl();
     clsmsg(vpmb);
     dfaClose(vpdat);
}
