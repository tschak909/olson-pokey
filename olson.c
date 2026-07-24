/**
 * @brief olson
 * @author Boards of Canada (Sandison/Eoin)
 * @transcribed Thomas Cherryhomes
 */

#include <stdint.h>
#include <atari.h>
#include <string.h>

/**
 * @brief gr8 display
 */
unsigned char *screen = (unsigned char *)0x1150;

#include "pic.h"
#include "dlist.h"
#include "note.h"

/**
 * @brief stereo pokey defines
 */
#define POKEY2_READ  (*(struct __pokey_read*)0xD210)
#define POKEY2_WRITE (*(struct __pokey_write*)0xD210)

/**
 * @brief MAX # of notes
 */
#define MAX_NOTES 101

/**
 * @brief prototype to set immediate VBI handler safely using SETVBV.
 */
extern void __fastcall__ setDeferredVBI(void);

/**
 * @brief VBI wrapper
 */
extern void __fastcall__ vbi(void);

/**
 * @brief NTSC values for note durations
 */
#define DUR_DOTWHOLE     133+67
#define DUR_WHOLE        133
#define DUR_DOTHALF      100
#define DUR_HALF         67
#define DUR_QUARTER      33
#define DUR_EIGHTH       17
#define DUR_SIXTEENTH    8
#define DUR_THIRTYSECOND 4

/**
 * @brief caption text
 */
const unsigned char caption[] = {
    // "boards of canada - olson                "
    0x62,0x6F,0x61,0x72,0x64,0x73,0x00,0x6F,0x66,0x00,
    0x63,0x61,0x6E,0x61,0x64,0x61,0x00,0x0D,0x00,0x6F,
    0x6C,0x73,0x6F,0x6E,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,

    // "music has the right to children (1998)  "
    0x6D,0x75,0x73,0x69,0x63,0x00,0x68,0x61,0x73,0x00,
    0x74,0x68,0x65,0x00,0x72,0x69,0x67,0x68,0x74,0x00,
    0x74,0x6F,0x00,0x63,0x68,0x69,0x6C,0x64,0x72,0x65,
    0x6E,0x00,0x08,0x11,0x19,0x19,0x18,0x09,0x00,0x00
};

/**
 * @brief Duration counters in VBLANKS
 */
uint8_t dur[4]={0,0,0,0};

/**
 * @brief Score index
 */
uint8_t idx[4]={0,0,0,0};

/**
 * @brief global frame counter
 */
uint8_t framecnt=0;

/**
 * @brief global volume fader
 */
uint8_t vol=0;

/**
 * @brief global volume fader delay
 */
uint8_t fader=15;
uint16_t faderCnt=0;

/**
 * @brief current voice
 */
uint8_t currentVoice=0;

/**
 * @brief enum for movement
 */
enum _movement
    {
        SCORE,
        CODA,
        END
    } movement = SCORE;

/**
 * @brief score element structure
 */
typedef struct _note
{
    uint8_t pitch;
    uint8_t dur;
} Note;

/**
 * @brief A single voice of the score (0-3)
 */
typedef struct _voice
{
    Note notes[MAX_NOTES];
} Voice;

/**
 * @brief pointers to all four voices.
 */
typedef struct _score
{
    Voice voice[4];
} Score;

/**
 * @brief score for main
 */
Score score =
    {
        {
            /* Voice 0 */
            {
                {
                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {E2,DUR_WHOLE},
                    {E2,DUR_HALF},
                    {F2S,DUR_HALF},
                    {F2,DUR_WHOLE},
                    {F2,DUR_WHOLE},

                    {0,0}
                }
            },

            /* Voice 1 */
            {
                {
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {G2S,DUR_WHOLE},
                    {G2S,DUR_HALF},
                    {A2S,DUR_HALF},
                    {G2S,DUR_WHOLE},
                    {G2S,DUR_WHOLE},

                    {0,0}
                }
            },

            /* Voice 2 */
            {
                {
                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {B2,DUR_WHOLE},
                    {B2,DUR_HALF},
                    {C3S,DUR_HALF},
                    {C3S,DUR_WHOLE},
                    {C3S,DUR_WHOLE},

                    {0,0}
                }
            },

            /* Voice 3 */
            {
                {
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_WHOLE},
                    {0,DUR_DOTHALF},



                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {F4S,DUR_DOTHALF},
                    {F4S,DUR_EIGHTH},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {0,DUR_THIRTYSECOND},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},
                    {G3S,DUR_WHOLE},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {0,DUR_SIXTEENTH},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},

                    {G3S,DUR_WHOLE},


                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {F4S,DUR_DOTHALF},
                    {F4S,DUR_EIGHTH},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {0,DUR_THIRTYSECOND},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},
                    {G3S,DUR_WHOLE},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {0,DUR_SIXTEENTH},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},

                    {G3S,DUR_WHOLE},


                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {F4S,DUR_DOTHALF},
                    {F4S,DUR_EIGHTH},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {0,DUR_THIRTYSECOND},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},
                    {G3S,DUR_WHOLE},
                    {0,DUR_THIRTYSECOND},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {0,DUR_SIXTEENTH},

                    {C4S,DUR_THIRTYSECOND},
                    {D4S,DUR_EIGHTH},
                    {C4S,DUR_DOTHALF},
                    {C4S,DUR_SIXTEENTH},

                    {G3S,DUR_THIRTYSECOND},
                    {A3S,DUR_EIGHTH},
                    {G3S,DUR_DOTHALF},

                    {G3S,DUR_WHOLE},

                    {255,255}
                }
            }
        }
    };

/**
 * @brief score for coda
 */
Score coda =
    {
        {
            /* Voice 0 */
            {
                {
                    {E2,DUR_DOTWHOLE},
                    {F2S,DUR_HALF},
                    {G2S,DUR_DOTWHOLE},

                    {E2,DUR_DOTWHOLE},
                    {F2S,DUR_HALF},
                    {G2S,DUR_DOTWHOLE},

                    {0,0}
                }
            },

            /* Voice 1 */
            {
                {
                    {G2S,DUR_DOTWHOLE},
                    {A2S,DUR_HALF},
                    {C3S,DUR_DOTWHOLE},

                    {G2S,DUR_DOTWHOLE},
                    {A2S,DUR_HALF},
                    {C3S,DUR_DOTWHOLE},

                    {0,0}
                }
            },

            /* Voice 2 */
            {
                {
                    {G3S,DUR_DOTWHOLE},
                    {G3S,DUR_HALF},
                    {D3S,DUR_DOTWHOLE},

                    {G3S,DUR_DOTWHOLE},
                    {G3S,DUR_HALF},
                    {D3S,DUR_DOTWHOLE},

                    {0,0}
                }
            },

            /* Voice 3 */
            {
                {
                    {E3,DUR_DOTWHOLE},
                    {D2S,DUR_HALF},
                    {F3,DUR_DOTWHOLE},

                    {E3,DUR_DOTWHOLE},
                    {D2S,DUR_HALF},
                    {F3,DUR_DOTWHOLE},

                    {255,255}
                }
            }
        }
    };

static uint16_t frame_count;
static uint8_t cluster_count;
static uint8_t glitch_mode=0;

void immediateVBI()
{
    if (movement == SCORE &&
        score.voice[3].notes[idx[3]].pitch == 255 &&
        score.voice[3].notes[idx[3]].dur == 255)
    {
        idx[0]=idx[1]=idx[2]=idx[3]=0;

        movement=CODA;
    }
    else if (movement == CODA &&
             coda.voice[3].notes[idx[3]].pitch == 255 &&
             coda.voice[3].notes[idx[3]].dur == 255)
    {
        idx[0]=idx[1]=idx[2]=idx[3]=0;

        movement=END;
    }

    if (!glitch_mode)
    {
        if (frame_count < 480)
        {
            if (POKEY_READ.random & 0x80)
            {
                OS.sdlst = (void *)POKEY_READ.random;
            }
            else
            {
                OS.sdlst = &dlist;
            }
        }
        else
        {
            glitch_mode=1;
        }
    }
    else
    {
        if (frame_count > 1800)
            if (POKEY_READ.random & 0x80)
            {
                cluster_count=30;
                frame_count = 0;
            }

        if (cluster_count)
        {
            OS.sdlst = POKEY_READ.random + 0xF200;
            cluster_count--;
        }
        else
            OS.sdlst = &dlist;
    }
    if (movement == SCORE)
    {
        for (currentVoice=0;currentVoice<4;currentVoice++)
        {
            uint8_t *p = &score.voice[currentVoice].notes[idx[currentVoice]].pitch;
            uint8_t *d = &score.voice[currentVoice].notes[idx[currentVoice]].dur;
            uint8_t pc = 0;

            if (vol<10)
            {
                if (!faderCnt)
                {
                    faderCnt=fader << 5;
                    vol++;
                    fader--;

                    if (OS.color2 < 0xA4)
                    {
                        OS.color2++;
                    }

                    if (OS.color1 < 0xAF)
                    {
                        OS.color1++;
                    }
                }
                else
                    faderCnt--;
            }

            if (!*p)
            {
                // We're asking this voice to be quiet.

                switch(currentVoice)
                {
                case 0:
                    POKEY_WRITE.audc1=0xA0;
                    POKEY2_WRITE.audc1=0xA0;
                    break;
                case 1:
                    POKEY_WRITE.audc2=0xA0;
                    POKEY2_WRITE.audc2=0xA0;
                    break;
                case 2:
                    POKEY_WRITE.audc3=0xA0;
                    POKEY2_WRITE.audc3=0xA0;
                    break;
                case 3:
                    POKEY_WRITE.audc4=0xA0;
                    POKEY2_WRITE.audc4=0xA0;
                    break;
                }
            }
            else
            {
                // set voice to global volume
                switch(currentVoice)
                {
                case 0:
                    POKEY_WRITE.audc1=0xA0 + vol;
                    POKEY2_WRITE.audc1=0xA0 + vol;
                    break;
                case 1:
                    POKEY_WRITE.audc2=0xA0 + vol;
                    POKEY2_WRITE.audc2=0xA0 + vol;
                    break;
                case 2:
                    POKEY_WRITE.audc3=0xA0 + vol;
                    POKEY2_WRITE.audc3=0xA0 + vol;
                    break;
                case 3:
                    POKEY_WRITE.audc4=0xA0 + vol + 4;
                    POKEY2_WRITE.audc4=0xA0 + vol + 4;
                    break;
                }
            }

            switch (currentVoice)
            {
            case 0:
                POKEY_WRITE.audf1=*p;
                POKEY2_WRITE.audf1=*p+2;
                break;
            case 1:
                POKEY_WRITE.audf2=*p;
                POKEY2_WRITE.audf2=*p+2;
                break;
            case 2:
                POKEY_WRITE.audf3=*p;
                POKEY2_WRITE.audf3=*p+2;
                break;
            case 3:
                POKEY_WRITE.audf4=*p;
                POKEY2_WRITE.audf4=*p;
                break;
            }

            if (*d)
                (*d)--;
            else
                idx[currentVoice]++;
        }

    }
    else if (movement == CODA)
    {
        for (currentVoice=0;currentVoice<4;currentVoice++)
        {
            uint8_t *p = &coda.voice[currentVoice].notes[idx[currentVoice]].pitch;
            uint8_t *d = &coda.voice[currentVoice].notes[idx[currentVoice]].dur;
            uint8_t pc = 0;

            if (!*p)
            {
                // We're asking this voice to be quiet.

                switch(currentVoice)
                {
                case 0:
                    POKEY_WRITE.audc1=0xA0;
                    POKEY2_WRITE.audc1=0xA0;
                    break;
                case 1:
                    POKEY_WRITE.audc2=0xA0;
                    POKEY2_WRITE.audc2=0xA0;
                    break;
                case 2:
                    POKEY_WRITE.audc3=0xA0;
                    POKEY2_WRITE.audc3=0xA0;
                    break;
                case 3:
                    POKEY_WRITE.audc4=0xA0;
                    POKEY2_WRITE.audc4=0xA0;
                    break;
                }
            }
            else
            {
                // set voice to global volume
                switch(currentVoice)
                {
                case 0:
                    POKEY_WRITE.audc1=0xA0 + vol;
                    POKEY2_WRITE.audc1=0xA0 + vol;
                    break;
                case 1:
                    POKEY_WRITE.audc2=0xA0 + vol;
                    POKEY2_WRITE.audc2=0xA0 + vol;
                    break;
                case 2:
                    POKEY_WRITE.audc3=0xA0 + vol;
                    POKEY2_WRITE.audc3=0xA0 + vol;
                    break;
                case 3:
                    POKEY_WRITE.audc4=0xA0 + vol;
                    POKEY2_WRITE.audc4=0xA0 + vol;
                    break;
                }
            }

            switch (currentVoice)
            {
            case 0:
                POKEY_WRITE.audf1=*p;
                POKEY2_WRITE.audf1=*p+2;
                break;
            case 1:
                POKEY_WRITE.audf2=*p;
                POKEY2_WRITE.audf2=*p+2;
                break;
            case 2:
                POKEY_WRITE.audf3=*p;
                POKEY2_WRITE.audf3=*p+2;
                break;
            case 3:
                POKEY_WRITE.audf4=*p;
                POKEY2_WRITE.audf4=*p;
                break;
            }

            if (*d)
            {
                if (!(framecnt & 0x1f) && vol > 0)
                    vol--;
                (*d)--;
            }
            else
            {
                idx[currentVoice]++;
                vol=10;
            }
        }
    }
    else if (movement == END)
    {
        POKEY_WRITE.audf1=POKEY_WRITE.audf2=POKEY_WRITE.audf3=POKEY_WRITE.audf4=0; // fin.
        POKEY2_WRITE.audf1=POKEY2_WRITE.audf2=POKEY2_WRITE.audf3=POKEY2_WRITE.audf4=0; // fin.
    }

    // Increment frame counter
    frame_count++;
    framecnt++;
}

void pic()
{
    OS.color1=0xA0;
    OS.color2=0xA0;
    memcpy(screen,pic_gr8,0x1E00);
    OS.sdlst = &dlist;
}

void init(void)
{
    pic();
    // Set sane initial values for POKEY, clear squares, zero volume
    POKEY_WRITE.audf1=POKEY_WRITE.audf2=POKEY_WRITE.audf3=POKEY_WRITE.audf4=0;
    POKEY_WRITE.audc1=POKEY_WRITE.audc2=POKEY_WRITE.audc3=POKEY_WRITE.audc4=0xA0;
    POKEY2_WRITE.audf1=POKEY_WRITE.audf2=POKEY_WRITE.audf3=POKEY_WRITE.audf4=0;
    POKEY2_WRITE.audc1=POKEY_WRITE.audc2=POKEY_WRITE.audc3=POKEY_WRITE.audc4=0xA0;

    // enable
    POKEY_WRITE.skctl=0x03;
    POKEY2_WRITE.skctl=0x03;

    // 64kHz master clock, no interrupts.
    POKEY_WRITE.audctl=0;
    POKEY2_WRITE.audctl=0;

    setDeferredVBI();
}

void olson(void)
{
    while(1);
}

void done(void)
{
}

void main(void)
{
    init();
    olson();
    done();
}
