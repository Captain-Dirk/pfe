/*
* 6301 Disassembler for DOS and UNIX - tested on LINUX
* just a debugging tool, not intended to generate
* code for re-assembling .
*
* Copyright (C) 1992,1993 by  GÅnther Thomsen <thomsen@cs.tu-berlin.de>
*
*    This program is free software; you can redistribute it and/or modify
*    it under the terms of the GNU General Public License as published by
*    the Free Software Foundation; either version 2 of the License, or
* (at your option) any later version.
*
*    This program is distributed in the hope that it will be useful,
*    but WITHOUT ANY WARRANTY; without even the implied warranty of
*    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*    GNU General Public License for more details.
*
*    You should have received a copy of the GNU General Public License
*    along with this program; if not, write to the Free Software
*    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*
*
* to make it: gcc [-O2 ] -o dis6301 dis6301.c
* or use an other ANSI C compatible C Compiler
* 
* Usage: dis6301 [source.filename [startaddr. [endaddr.]]] [>dest.filename]
*    Startaddr, endaddr are interpreted as hexadecimal values.
*    Disassambling ever starts at the first byte of the source,
*    the start addresses above is the offset displayed - default is 0x0000.
*    Disassembling ends with the end of the source or at source
*    byte positions endaddr - startaddr .
*    If no source.filename is specified stdin is used.
* 
********************************************************************
*/

/* RCS: $Id: dis6301.c,v 1.1.1.1 1997/01/19 20:28:43 duz Exp $ */

/*
*  The (Hitachi) mnemonics XGDX , LSRD , ASLD          
*               will be displayed as XDX  , LRD  , ALD
*
*  Instructions with implied addressing the target is mostly shown as seperate
*  operand               CPX addr --> CP X,addr
* 			 LDD addr --> LD D,addr
*			 PULX	 --> PUL X
* 		but :   INX,DES...
*/

#include <stdio.h>
#include <string.h>
#include <errno.h>


enum EBOOLEAN {FALSE,TRUE};
typedef enum EBOOLEAN BOOLEAN;

/* #define DUMP **********/
/* #define TESTMODE  **************/

enum EADRESSIERUNG {IMMEDIATE, DIRECT, INDEXED, EXTENDED,
                    IMPLIED, RELATIVE, IMMEDIATE_DIRECT, IMMEDIATE_INDEXED};
typedef enum EADRESSIERUNG ADRESSIERUNG;

const char RCS[]="$Id: dis6301.c,v 1.1.1.1 1997/01/19 20:28:43 duz Exp $";

BOOLEAN interpret (short int b,char *m,char *op,char *adr,char *source);
ADRESSIERUNG mnemonic80hsub (short int b,char m[4],char *op);
ADRESSIERUNG mnemonic40hsub (short int b,char m[4],char *op);
ADRESSIERUNG branchsub (short int b,char *m);
ADRESSIERUNG mnemonic30hsub (short int b,char *m,char *op);
ADRESSIERUNG mnemonic0sub (short int b,char *m);
BOOLEAN fetchbyte (int *value,char *source);
char *makeext (char *buffer,char *filename,char *ext);

const char REGISTER[5]={'A','B','D','X','S'};
#define D_REG 2
#define X_REG 3
#define S_REG 4

const char mnemonics80h[16][4]={"SUB","CMP","SBC","###",
			  "AND","BIT","LDA","STA",
			  "EOR","ADC","ORA","ADD",
			  "###","###","LD" ,"ST"};

const char mnemonics40h[16][4]={"NEG","AIM","OIM","COM",
			  "LSR","EIM","ROR","ASR",
			  "ASL","ROL","DEC","TIM",
			  "INC","TST","JMP","CLR"};

const char branch[16][4]={"BRA","BNE","BHI","BLS",
		    "BCC","BCS","BNE","BEQ",
		    "BVC","BVS","BPL","BMI",
		    "BGE","BLT","BGT","BLE"};

const char mnemonics30h[16][4]={"TSX","INS","PUL","PUL",
			  "DES","TXS","PSH","PSH",
			  "PLX","RTS","ABX","RTI",
			  "PSX","MUL","WAI","SWI"};

const char mnemonics0[32][4]={"???","NOP","???","???",
			"LRD","ALD","TAP","TPA",
			"INX","DEX","CLV","SEV",
			"CLC","SEC","CLI","SEI",
			"SBA","CBA","???","???",
			"???","???","TAB","TBA",
			"XDX","DAA","SLP","ABA",
			"???","???","???","???"};

const char subcalls[2][4]={"BSR","JSR"};

const char xarithmetics[2][4]={"SUB","ADD"}; /* 16bit Extensions of the 6301 */

#define CPX "CP"
#define LD "LD"
#define ST "ST"
#define UMO "???" /* Uknown Mnemonic Object */

FILE *dump;
unsigned int mpc;  /********* GLOBAL ************/

int main (int argc,char *argv[])
{
  int b;
  unsigned int mpco,mpstart,mpend;
  BOOLEAN success;
  char mnemonic[4];
  char adr[11];
  char source[10]={'\0'};
  char op;
  char buffer[100];

  mpstart=0;
  mpend=0xFFFF;
  if (--argc)
  {
    #ifdef DUMP
    dump=fopen (argv[1],"r");
    #else
    dump=fopen (makeext (buffer,argv[1],"bin"),"rb"); /* Binary file */
    #endif
    if (--argc)
    {
      sscanf (argv[2],"%x",&mpstart);
      if (--argc) sscanf (argv[3],"%x",&mpend);
    }
    ;
  }
  else dump=stdin;
  if (dump)
  {
    #ifdef DUMP
    while (fetchbyte (&b,source))  /* read until mpstart */
      if (mpc+1>=mpstart) break;
      else source[0]='\0';
    #else
    mpc=mpstart;
    fetchbyte (&b,source);
    #endif

    do                          /******** main loop *****************/
    {
      mpco=mpc-1; /* save mpc */
      success=interpret ((short int)b,mnemonic,&op,adr,source);
      printf ("%04X: %-10s %s %c",mpco,source,mnemonic,op);
      if (*adr)
      {
	if (op!=' ') putchar (',');
	printf ("%s",adr);
      }
      putchar ('\n');
      source[0]='\0'; /*strlne (source)=0*/
    }
    while ((fetchbyte (&b,source))&& (mpc<=mpend));

    fclose (dump);
    return (0);
  }
  else puts ("File open error!");
  /* fclose (dump); * isn't open !? */
  return (1); /* return error code to OS */
}


BOOLEAN interpret (short int b,char *m,char *op,char *adr,char *source)
{
  ADRESSIERUNG adressierung;
  char buffer[7];
  unsigned int lo,hi;

  if (b&128) adressierung=mnemonic80hsub (b,m,op);
  else if (b&64) adressierung=mnemonic40hsub (b,m,op);
       else if (b&32) if (b&16) adressierung=mnemonic30hsub (b,m,op);
		      else {
			     *op=' ';
			     adressierung=branchsub (b,m);
			   }
	    else
	    {
	      adressierung=mnemonic0sub (b,m);
	      *op=' ';
	    }
  if (m[0]=='?')
  {
    adressierung=IMPLIED;
    *op=' ';
  }
  strcpy (adr,"");
  strcpy (buffer,"");
  SWITCHADR: switch (adressierung)
  {
  case IMPLIED: break;
  case IMMEDIATE: fetchbyte (&hi,source);
		  if ((*op==REGISTER[D_REG])|| (*op==REGISTER[X_REG])|| (*op==REGISTER[S_REG])|| (b==0x8C/*CPX*/))
		  {  /* 16Bit Immediate */
		    fetchbyte (&lo,source);
		    sprintf (buffer,"#0%04X%c", (hi<<8)+lo,'h');
		  }
		  else sprintf (buffer,"#0%02hX%c",hi,'h');
		  break;
  case EXTENDED: fetchbyte (&hi,source);
		 fetchbyte (&lo,source);
		 sprintf (buffer,"0%04X%c", (hi<<8)+lo,'h');
		 break;
  case DIRECT: fetchbyte (&lo,source);
	       sprintf (buffer,"0%02X%c",lo,'h');
	       break;
  case INDEXED: fetchbyte (&lo,source);
		sprintf (buffer,"X%+-d",lo); /* offset 0..255 */
		break;
  case RELATIVE: fetchbyte (&lo,source);
		 sprintf (buffer,"0%04X%c",mpc+ (signed char)lo,'h');
		 break;
  case IMMEDIATE_DIRECT: fetchbyte (&hi,source); /* immediate data */
                         sprintf (adr,"#0%02Xh ",hi);
                         adressierung=DIRECT;
                         goto SWITCHADR;
  case IMMEDIATE_INDEXED: fetchbyte (&hi,source);
                          sprintf (adr,"#0%02Xh ",hi);
                          adressierung=INDEXED;
                          goto SWITCHADR;
  }
  strcat (adr,buffer);

  return ((BOOLEAN)! (m[0]=='?'));
}



/*******************  Op-Codes >=80h **************************/
ADRESSIERUNG mnemonic80hsub (short int b,char *m,char *op)
{
  ADRESSIERUNG adressierung;
  short int mnc;

  adressierung= (ADRESSIERUNG) (b>>4) & 3;
  *op=' ';
  if ((mnc=b&15)==13)
    if (! (b&64))
      strcpy (m,subcalls[adressierung==IMMEDIATE?adressierung=RELATIVE,0:1]);
    else
    {
      strcpy (m,ST);
      *op=REGISTER[D_REG];
    }
  else
    if (mnc==12) if (! (b&64))
		   { strcpy (m,CPX); *op='X'; }
		 else { strcpy (m,LD);  *op=REGISTER[D_REG]; }
    else if (mnc==3){ strcpy (m,xarithmetics[ (b>>6)&1]);*op=REGISTER[D_REG]; }
      else
      {
	strcpy (m,mnemonics80h[mnc]);
	if (mnc==15&&adressierung==IMMEDIATE) strcpy (m,UMO);
	if (mnc==7&&adressierung==IMMEDIATE) strcpy (m,UMO);
	if (mnc>13) if (b&64) *op=REGISTER[X_REG];
		    else *op=REGISTER[S_REG];
	else if (mnc<12) *op=REGISTER[ (b>>6) & 1]; /* Akkumulator */
      }
  return (adressierung);
}


/******************  Op-Codes 40h...7Fh ************************/
ADRESSIERUNG mnemonic40hsub (short int b,char *m,char *op)
{
  ADRESSIERUNG adressierung;
  short int mnc;

  adressierung= (ADRESSIERUNG) (b>>4) & 3;
  *op=' ';
  mnc=b & 15;
  strcpy (m,mnemonics40h[mnc]);
  if (mnc==1||mnc==2||mnc==5||mnc==0xB||mnc==0xE) /* Raum fÅr Verbesserungen !*/
    if (! (b&32)) strcpy (m,UMO);
    else {if (mnc<14) if (adressierung==INDEXED) adressierung=IMMEDIATE_INDEXED;
		      else adressierung=IMMEDIATE_DIRECT;}
  else if (adressierung==IMMEDIATE)
       {
	 adressierung=IMPLIED;
         *op='A';
       }
       else if (adressierung==DIRECT)
	    {
	      adressierung=IMPLIED;
	      *op='B';
	    }
  return (adressierung);
}



/***************** OP-Codes 20h..2fh :  BRANCH ****************/
ADRESSIERUNG branchsub (short int b,char *m)
{
  ADRESSIERUNG adressierung;

  adressierung=RELATIVE;
  strcpy (m,branch[b&15]);
  return (adressierung);
}



/**************** OP-Codes 30h..3fh *************************/
ADRESSIERUNG mnemonic30hsub (short int b,char *m,char *op)
{
  ADRESSIERUNG adressierung;

  adressierung=IMPLIED;
  strcpy (m,mnemonics30h[b&15]);
  if ((b&2) && ! (b&8)) *op=REGISTER[b&1];
  else *op=' ';
  return (adressierung);
}


/***************  Op-Codes 0...1fh ***************************/
ADRESSIERUNG mnemonic0sub (short int b,char *m)
{
  ADRESSIERUNG adressierung;

  adressierung=IMPLIED;
  strcpy (m,mnemonics0[b&31]);
  return (adressierung);
}


int freadline (FILE *fd,char *line)
{
  int c;

  while ((c=getc (fd))!=EOF)
  {
   if ((*line++=c)=='\xA') /* CR wird von getc() Åberlesen */
    {
      * (--line)='\0';
      /* getc (fd);  LF Åberlesen im binÑrmodus*/
      return (1);
    }
  }
  * (line)='\0';
  return (EOF);
}


#ifdef TESTMODE

BOOLEAN fetchbyte (int *value,char *source)
{
  BOOLEAN success;
  static char t[81];

  mpc++;
  if (success= (BOOLEAN)scanf ("%2x",value))
    sprintf (&source[strlen (source)],"%02X ",*value);
  return (success);
}
#endif

#ifdef dump  /* dumpfile */
BOOLEAN fetchbyte (int *value,char *source)
{
  char s[255];
  static char t[81];
  static tx;

  if (! (mpc&15))
    {
     if (freadline (dump,t)==EOF) return (FALSE);
     tx=0;
     sscanf (t+tx,"%4x:",&mpc);
     tx+=5;
    }

  mpc++;
  sscanf (t+tx,"%2x",value);
  sprintf (&source[strlen (source)],"%02X ",*value);
  tx+=3;
  /* if (! (mpc&15)) scanf (t+tx," %*16s",s); ASCII-Dump Åberlesen */
  return (TRUE);
}
#else
BOOLEAN fetchbyte (int *value,char *source)
{
  mpc++;
  *value=getc (dump);
  sprintf (&source[strlen (source)],"%02X ",*value);
  return (*value!=EOF);
}
#endif

char *makeext (char *buffer,char *filename,char *ext)
{
   if (!strchr (filename,'.'))
   {
     strcpy (buffer,filename);
     strcat (buffer,".");
     strcat (buffer,ext);
     return (buffer);
   }
   else return (filename);
}


