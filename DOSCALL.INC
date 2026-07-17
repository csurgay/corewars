COMMENT 	*

			Program name: DOSCALL.INC

		       Specification: Constant & macros for .EXE programs

		   Author of program: Csurgay Peter  277-5616  Info I/2. tk.

		    Date of creation: 1990.03.06.

		Date of last edition: 1990.03.06.

		*


;------------------------------------------------------------------------------
;
; *****   CHARACTER CONSTANTS	*****
;
CR		EQU	13D	; CARRIAGE RETURN
LF		EQU	10D	; LINE FEED
SPACE		EQU	32D
TAB		EQU	09	; TABULATOR
FF		EQU	14D	; FORM FEED
EOF		EQU	26D	; END OF FILE
KEY_LEFT	EQU	75
KEY_RIGHT	EQU	77
KEY_UP		EQU	72
KEY_DOWN	EQU	80
KEY_PGDN	EQU	81
KEY_PGUP	EQU	73
KEY_HOME	EQU	71
KEY_END 	EQU	79
KEY_INSERT	EQU	82
KEY_DEL 	EQU	83
KEY_BACKSP	EQU	14
KEY_ENTER	EQU	28
KEY_PADPLUS	EQU	78
KEY_PADMINUS	EQU	74
KEY_PRTSCR	EQU	55
KEY_ESC 	EQU	1
KEY_NLOCK	EQU	69
KEY_F1		EQU	59
KEY_F2		EQU	60

;------------------------------------------------------------------------------
;
; *****   DOS INTERRUPT CONSTATNTS   *****
;
INT_EXIT	EQU	20H	; NORMAL EXIT OR PROGRAM
INT_DOS 	EQU	21H	; DOS FUNCTION SERVICE
INT_EXIT_AD	EQU	22H	; ADDRESS OF EXIT
INT_CTBR_AD	EQU	23H	; ADDRESS OF CONTROLL-BREAK EXIT
INT_CRER_AD	EQU	24H	; ADDRESS OF CRITICAL ERROR HANDLE
INT_DISC_RD	EQU	25H	; DIRECT DISC READ
INT_DISC_WR	EQU	26H	; DIRECT DISC WRITE
INT_STAY	EQU	27H	; EXIT AND STAY RESIDENT

;------------------------------------------------------------------------------
;
; *****   STANDARD FILE HANDLE CONSTANTS   *****
;
DOS_STRDCHE	EQU	01	; CHAR FROM 'ST_IN' WITH ECHO
DOS_STRDCH	EQU	08	; CHAR FROM 'ST_IN'
DOS_STWRCH	EQU	02	; CHAR TO 'ST_OUT'
DOS_PRWRCH	EQU	05	; CHAR TO 'ST_PRN'
DOS_STRDSTR	EQU	0AH	; STRING FROM 'ST_IN'
DOS_STWRSTR	EQU	09	; STRING TO 'STOUT'
DOS_STDI_IO	EQU	06	; DIRECT INPUT/OUTPUT
 DOS_STDI_IO_IN EQU	0FFH	 ; DIRECT I/O - INPUT
DOS_STDIIN	EQU	07	; DIRECT BEOLVASAS
DOS_STIN_CHECK	EQU	0BH	; 'STIN' STATUS CHECK
DOS_STIN_CLEAR	EQU	OCH	; 'STIN' BUFFER CLEAR
DOS_EXITPRG	EQU	4CH	; EXIT PROGRAM

;------------------------------------------------------------------------------
;
; *****   MACRO FOR CALL THE DOS FUNCTION SERVICE   *****
;
DOSCALL 	MACRO	FNC_CODE, SUBFNC_CODE	;; CALL DOS FUNC SERVICE
		IFNB	<SUBFNC_CODE>
			MOV	AL,SUBFNC_CODE	;;  IN: AL,<AH>
		ENDIF				;;  OUT: AX-ERRORCODE
			MOV	AH,FNC_CODE
			INT	INT_DOS
		ENDM

;------------------------------------------------------------------------------
;
; *****   HANDLES OF THE STANDARD FILES   *****
;
HND_ST_IN	EQU	0	; STANDARD INPUT
HND_ST_OUT	EQU	1	; STANDARD OUTPUT
HND_ST_ERR	EQU	2	; STANDARD ERROR
HND_ST_AUX	EQU	3	; STANDARD AUXILLARY DEVICE
HND_ST_PRN	EQU	4	; STANDARD PRINTER

;------------------------------------------------------------------------------
;
; *****   FILE CONTROLL BLOCK CSIZIOK	*****
;

DOS_SETDTA	EQU	1AH
DOS_FSFRST	EQU	11H
DOS_FSNEXT	EQU	12H

;---------------------------------------------
FCB		STRUC
		DRIVE	DB	0
		FNAME	DB	'        '
		FEXT	DB	'   '
		BLOCK	DW	0
		RECSIZ	DW	0
		FILSIZ	DW	0
		DATE	DW	0
		TIME	DW	0
		RES_FCB DB	8 DUP (0)
		CURREC	DB	0
		RNDREC	DD	0
FCB		ENDS

;---------------------------------------------
FCBCLL		MACRO	CODE, FCB_ADDR
			MOV	DX, OFFSET FCB_ADDR
			DOSCALL CODE
			TEST	AL, AL
		ENDM


;------------------------------------------------------------------------------
;
; *****   MACROS FOR READ & WRITE STRINGS   *****
;
WRSTR		MACRO	STRING
			LEA	DX,STRING
			DOSCALL DOS_STWRSTR
		ENDM

;------------------------------------------------------------------------------
RDSTR		MACRO	STR_BUFFER
			MOV	DX,OFFSET STR_BUFFER
			DOSCALL DOS_STRDSTR
		ENDM

;------------------------------------------------------------------------------
TRCMSG		MACRO	STRING
		IFDEF	TRACE
			PUSH	AX
			PUSH	DX
			MOV	DX,OFFSET STRING
			DOSCALL DOS_STWRSTR
			POP	DX
			POP	AX
		ENDIF
		ENDM

;------------------------------------------------------------------------------
;
; *****   BIOS CONSTANTS   *****
;
KEYBRD_F	EQU	16H
KBD_GETABUTTON	EQU	0
KBD_LDABUTTON	EQU	1
KBD_GETSHIFTST	EQU	2
SCREEN_F	EQU	10H
VID_SCROLL_UP	EQU	6
VID_GETMODE	EQU	0FH
SCR_CURSIZE	EQU	01H
SCR_CURPOS	EQU	02H



;------------------------------------------------------------------------------
;
; *****   BIOS FUNCTION CALLS	*****
;
CUR_POS 	MACRO	SOR, OSZLOP
			PUSH	AX
			PUSH	BX
			PUSH	DX
			MOV	AH, SCR_CURPOS
			MOV	DH, SOR
			MOV	DL, OSZLOP
			MOV	BH, 0
			INT	SCREEN_F
			POP	DX
			POP	BX
			POP	AX
		ENDM

CUR_SIZE	MACRO	BEGIN_LINE, END_LINE
			PUSH	AX
			PUSH	CX
			MOV	CH, BEGIN_LINE
			MOV	CL, END_LINE
			MOV	AH, SCR_CURSIZE
			INT	SCREEN_F
			POP	CX
			POP	AX
		ENDM

;------------------------------------------------------------------------------
KEYBRD		MACRO	KBRD_SUBFUNC
			MOV	AH, KBRD_SUBFUNC
			INT	KEYBRD_F
		ENDM

;------------------------------------------------------------------------------
BVIDEO		MACRO	BVID_SUBFUNC
			MOV	AH, BVID_SUBFUNC
			INT	SCREEN_F
		ENDM


;------------------------------------------------------------------------------
;
; *****   DOS FILE-HANDLE   *****
;
DOS_CRE_TRUNC	EQU	3CH	; CREATE FILE-H. (TRUNCATE)
DOS_CRE_NTRUNC	EQU	5BH	; CREATE FILE_H. (NOT TRUNCATE)
DOS_OPEN	EQU	3DH	; OPEN FILE OR DEVICE
  DOS_OP_READ	EQU	0	  ; TO READ
  DOS_OP_WRIT	EQU	1	  ; TO WRITE
  DOS_OP_RW	EQU	2	  ; TO READ & WRITE
  DOS_OP_NOINH	EQU	80H	  ; NOT INHERIT
  DOS_OP_COMP	EQU	0	  ; COMPATIBLE MODE
  DOS_OP_PHREAD EQU	30H	  ; PROHIBIT READ
  DOS_OP_PHWRIT EQU	20H	  ; PROHIBIT WRITE
  DOS_OP_PHRW	EQU	10H	  ; PROHIBIT READ & WRITE
  DOS_OP_PHNONE EQU	40H	  ; NONE IS PROHIBITED
DOS_CLOSE	EQU	3EH	; CLOSE FILE-HANDLE
DOS_READ	EQU	3FH	; READ FROM FILE-HANDLE
DOS_WRITE	EQU	40H	; WRITE TO FILE-HANDLE
DOS_MOVPTR	EQU	42H	; MOVE FILE-POINTER
  DFBP		EQU	0	  ; TO BEGIN OF FILE
  DFEP		EQU	2	  ; TO END OF FILE
  DFCP		EQU	1	  ; TO CURRENT POINTER
DOS_IOCTL	EQU	44H	; INPUT/OUTPUT CONTROLL
  DOS_IOC_D_CHK EQU	0	  ; CHECK HANDLE
  DOS_IOC_D_SET EQU	1	  ; SET HANDLE
  DOS_IOC_C_RE	EQU	2	  ; READ CHANNEL
  DOS_IOC_C_WR	EQU	3	  ; WRITE CHANNEL
  DOS_IOC_DS_RE EQU	4	  ; READ DISC CHANNEL
  DOS_IOC_DS_WR EQU	5	  ; WRITE DISC CHANNEL
  DOS_IOC_I_CHK EQU	6	  ; CHECK INPUT STATUS
  DOS_IOC_O_CHK EQU	7	  ; CHECK OUTPUT STATUS
DOS_DUPHND	EQU	45H	; DUPLICATE HANDLE
DOS_REDHND	EQU	46H	; HANDLE REDIRECTION

;------------------------------------------------------------------------------
;
; *****   DOS FUNCTION CODES   *****
;
DOS_GETTIME	EQU	2CH
DOS_RDINT	EQU	35H
DOS_WRINT	EQU	25H

;------------------------------------------------------------------------------
;
; *****   MACROS FOR DOS FILE-HANDLE   *****

HNDCRE		MACRO	CODE, FILESPEC		;; CREATE FILE-HANDLE
			LEA	DX, FILESPEC	;; ADDR OR FILESPEC
			DOSCALL CODE
		ENDM

;------------------------------------------------------------------------------
HNDCALL 	MACRO	CODE, HANDLE		;; CALL F-H FUNCTION
			MOV	BX, HANDLE
			DOSCALL CODE
		ENDM

;------------------------------------------------------------------------------
RDFNAME 	MACRO	FILENAME_BUFF
			PUSH	BX
			RDSTR	FILENAME_BUFF		   ;
			MOV	BL,FILENAME_BUFF[1]	   ; FILENAME
			XOR	BH,BH			   ;   VEGERE 0
			MOV	FILENAME_BUFF[BX+2],0	   ;
			POP	BX
		ENDM

;------------------------------------------------------------------------------
OPFILE		MACRO	FILENAME, HANDLE, OPENMODE
			PUSH	DX
			LEA	DX, FILENAME
			DOSCALL DOS_OPEN, OPENMODE
			MOV	HANDLE, AX
			POP	DX
		ENDM

;------------------------------------------------------------------------------
CLFILE		MACRO	HANDLE
			PUSH	BX
			MOV	BX,HANDLE
			DOSCALL DOS_CLOSE
			POP	BX
		ENDM

;------------------------------------------------------------------------------
RDFILE		MACRO	HANDLE, PUFF, PUFF_LE, PUFF_IN
			PUSH	BX
			PUSH	CX
			PUSH	DX
			MOV	BX, HANDLE
			LEA	DX, PUFF
			MOV	CX, PUFF_LE
			DOSCALL DOS_READ
			MOV	PUFF_IN, AX
			POP	DX
			POP	CX
			POP	BX
		ENDM

;------------------------------------------------------------------------------
WRFILE		MACRO	HANDLE, PUFF, PUFF_LE, PUFF_OUT
			PUSH	BX
			PUSH	CX
			PUSH	DX
			MOV	BX, HANDLE
			LEA	DX, PUFF
			MOV	CX, PUFF_LE
			DOSCALL DOS_WRITE
			MOV	PUFF_OUT, AX
			POP	DX
			POP	CX
			POP	BX
		ENDM

;------------------------------------------------------------------------------
MOVPTR		MACRO	HANDLE, HIGH_W, LOW_W, WHICH_PTR, FPTR_H, FPTR_L
			MOV	BX, HANDLE
			MOV	CX, HIGH_W
			MOV	DX, LOW_W
			MOV	AL, WHICH_PTR
			DOSCALL DOS_MOVPTR
		IFNB	<FPTR_H>
			MOV	FPTR_H, DX
			MOV	FPTR_L, AX
		ENDIF
		ENDM

;------------------------------------------------------------------------------
ACCMOD		RECORD	INH:1, SHARE:3, ACC_RES:1=0, ACCESS:3;
; RECORD FOR THE ELERESI MODE BYTE

;------------------------------------------------------------------------------
;
; *****   ERROR MESSAGES   *****
;
;ERROR_HANDLE	 MACRO ERR_LABEL
;		 LOCAL	 ERR_TOVABB
;			 CALL	 ERROR_SUBR_L
;			 JNC	 ERR_TOVABB
;			 JMP	 ERR_LABEL
;ERR_TOVABB:		 NOP
;		 ENDM
;
;------------------------------------------------------------------------------
;ERROR_SUBR	 MACRO
;ERROR_SUBR_L		 PROC NEAR
;			 PUSH	 DX
;			 JNC	 ERR_SUB_EXIT
;			 MOV	 DL,AL
;			 XOR	 DH,DH
;			 SHL	 DX,1
;			 SHL	 DX,1
;			 SHL	 DX,1
;			 SHL	 DX,1
;			 SHL	 DX,1
;			 ADD	 DX,OFFSET ERROR_MSGS_L
;			 DOSCALL DOS_STWRSTR
;			 STC
;ERR_SUB_EXIT:		 POP	 DX
;			 RET
;ERROR_SUBR_L		 ENDP
;		 ENDM
;
;------------------------------------------------------------------------------
;ERROR_MSGS	 MACRO
;ERROR_MSGS_L	 DB	 '*?? Illeg†lis hibaÅzenet       $'
;		 DB	 '*01 Alfunkci¢ k¢dja ÇrvÇnytelen$'
;		 DB	 '*02 Nincs ilyen file           $'
;		 DB	 '*03 Nincs ilyen path           $'
;		 DB	 '*04 Nincs tîbb file-sorsz†m    $'
;		 DB	 '*05 Tiltott elÇrÇs             $'
;		 DB	 '*06 NemlÇtezì sorsz†m          $'
;		 DB	 '*07 SÇrÅlt mem¢riale°r¢ blokk  $'
;		 DB	 '*08 Nincs elÇg mem¢ria         $'
;		 DB	 '*09 Illeg†lis mem¢riablokkcim  $'
;		 DB	 '*0A Illeg†lis kîrnyezet        $'
;		 DB	 '*0B êrvÇnytelen form†tum       $'
;		 DB	 '*0C Illeg†lis elÇrÇsi m¢d      $'
;		 DB	 '*0D Illeg†lis adatok           $'
;		 DB	 '*0E A fene tudja, mifÇle hiba  $'
;		 DB	 '*0F Illeg†lis drive            $'
;		 DB	 '*10 Kurrens dir. nem tîrîlhetì $'
;		 DB	 '*11 KÅlînbîzì drive-ok         $'
;		 DB	 '*12 Nincs tîbb ilyen file      $'
;		 DB	 '*13 çr†svÇdett lemez           $'
;		 DB	 '*14 Rossz lemez                $'
;		 DB	 '*15 A drive nem ÅzemkÇsz       $'
;		 DB	 '*16 Lemezkez. parancs illeg†lis$'
;		 DB	 '*17 CRC hiba                   $'
;		 DB	 '*18 HosszparamÇter ÇrvÇnytelen $'
;		 DB	 '*19 Sikertelen s†vkeresÇs      $'
;		 DB	 '*1A Nem MS-DOS lemez           $'
;		 DB	 '*1B Sikertelen szektorkeresÇs  $'
;		 DB	 '*1C Papir kifogyott            $'
;		 DB	 '*1D çr†si hiba                 $'
;		 DB	 '*1E Olvas†si hiba              $'
;		 DB	 '*1F èltal†nos hiba             $'
;		 DB	 '*20 Illeg†lis file-megoszt†s   $'
;		 DB	 '*21 Lock-olt file              $'
;		 DB	 '*22 Rossz lemez                $'
;		 DB	 '*23 Nem elÇretì FCB            $'
;		 ENDM

