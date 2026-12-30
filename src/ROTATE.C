#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   ROTATE.C                                                              *
 *                                                                         *
 *   Bit rotation for Video Poker:values of 32, 16 and 8 bits rotated       *
 *   right or left by a number of places.  Only rotr32() is used, by       *
 *   the random-number generator.  The five others are linked in with      *
 *   it.                                                                   *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   ROTATE.C                                                              *
 *                                                                         *
 *   Bit rotation for Video Poker: values of 32, 16 and 8 bits rotated     *
 *   right or left by a number of places.  Only rotr32() is used, by       *
 *   the random-number generator.  The five others are linked in with      *
 *   it.                                                                   *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

/*
Rotates a 32-bit value right by count places.
*/
#ifdef GCWINNT
unsigned long rotr32(                     /* rotate 32 bits right      */
                     unsigned long value, /*   value                   */
                     short count)         /*   places                  */
#else
unsigned long rotr32(                     /* rotate 32 bits right      */
                     unsigned long value, /*   value                   */
                     int count)           /*   places                  */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
    /* the bit that drops off comes back at the top */
    bit = (int)(value & 1);
    value >>= 1;
    if (bit) {
      value |= 0x80000000L;
    }
  }
  return (value);
}

/*
Rotates a 32-bit value left by count places.
*/
#ifdef GCWINNT
unsigned long rotl32(                     /* rotate 32 bits left       */
                     unsigned long value, /*   value                   */
                     short count)         /*   places                  */
#else
unsigned long rotl32(                     /* rotate 32 bits left       */
                     unsigned long value, /*   value                   */
                     int count)           /*   places                  */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
    /* the bit that drops off comes back at the bottom */
    bit = (value & 0x80000000L) ? 1 : 0;
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
}

/*
The 16-bit version of rotr32().  (sic) The top bit is set with the 32-bit
constant, so it is lost: the routine only shifts.
*/
#ifdef GCWINNT
unsigned short rotr16(                /* rotate 16 bits right                */
                unsigned short value, /*   value                             */
                short count)    /*   places                            */
#else
unsigned rotr16(                /* rotate 16 bits right                */
                unsigned value, /*   value                             */
                int count)      /*   places                            */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
    bit = value & 1;
    value >>= 1;
    if (bit) {
#ifdef GCWINNT
      value |= 0x80000000L;
#else
      value |= 0x8000;
#endif
    }
  }
  return (value);
}

/*
The 16-bit version of rotl32().  (sic) The test uses the 32-bit constant,
so it is never true: the routine only shifts.
*/
#ifdef GCWINNT
unsigned short rotl16(                /* rotate 16 bits left                 */
                unsigned short value, /*   value                             */
                short count)    /*   places                            */
#else
unsigned rotl16(                /* rotate 16 bits left                 */
                unsigned value, /*   value                             */
                int count)      /*   places                            */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
#ifdef GCWINNT
    bit = (value & 0x80000000L) ? 1 : 0;
#else
    bit = (value & 0x8000) ? 1 : 0;
#endif
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
}

/*
The 8-bit version of rotr32(), with the same mistake as rotr16().
*/
#ifdef GCWINNT
unsigned char rotr8(                     /* rotate 8 bits right        */
                    unsigned char value, /*   value                    */
                    short count)         /*   places                   */
#else
unsigned char rotr8(                     /* rotate 8 bits right        */
                    unsigned char value, /*   value                    */
                    int count)           /*   places                   */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
    bit = value & 1;
    value >>= 1;
    if (bit) {
#ifdef GCWINNT
      value |= 0x80000000L;
#else
      value |= 0x8000;
#endif
    }
  }
  return (value);
}

/*
The 8-bit version of rotl32(), with the same mistake as rotl16().
*/
#ifdef GCWINNT
unsigned char rotl8(                     /* rotate 8 bits left         */
                    unsigned char value, /*   value                    */
                    short count)         /*   places                   */
#else
unsigned char rotl8(                     /* rotate 8 bits left         */
                    unsigned char value, /*   value                    */
                    int count)           /*   places                   */
#endif
{
  int i, bit;

  for (i = 0; i < count; i++) {
#ifdef GCWINNT
    bit = (value & (unsigned char)0x80000000L) ? 1 : 0;
#else
    bit = (value & (unsigned char)0x8000) ? 1 : 0;
#endif
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
}
