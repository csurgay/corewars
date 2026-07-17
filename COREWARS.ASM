COMMENT 	*

			     Program: COREWARS.ASM

		       Specification: Core Wars main part

		  Author of programs: Halvaksz Zoltan  Info I/2. tk.
					   Hecules graphics
				      Peter Csurgay    Info I/2. tk.
					   Redcode, Mars, Editor, Debugger

		    Date of creation: 1990.03.17.

		Date of last edition: 1990.05.11.

		*



;------------------------------------------------------------------------------
;		      *****   ARENA  SEGMENT   *****			      |
;------------------------------------------------------------------------------
MYARENA 	SEGMENT
A_LE		EQU	8000			; lenght of the ARENA
ARENA		DW	A_LE*4 DUP (0)		; ARENA in words
		ORG	ARENA
ARENA_B 	DB	A_LE*8 DUP (0)		; ARENA in bytes
MYARENA 	ENDS


;------------------------------------------------------------------------------
;		      *****   PROGRAM SEGMENT	*****			      |
;------------------------------------------------------------------------------
MYPROG		SEGMENT
		ASSUME	CS:MYPROG		; Program segment
		ASSUME	DS:MYDATA		; Data segment
		ASSUME	ES:MYARENA		; Arena segment
		ASSUME	SS:MYSTACK		; Stack segment

ENTRY:
		JMP	START

		INCLUDE DOSCALL.INC		; Nothing special
		INCLUDE CW_MACRO.INC		; Core Wars macro service
		INCLUDE CW_GRAPH.INC		; Hercules graphic routines
		INCLUDE CW_REDCD.INC		; Redcode assembler
		INCLUDE CW_MARS.INC		; Memory array redcode system
		INCLUDE CW_INT.INC		; Keyboard interrupt handler
		INCLUDE CW_TEXT.INC		; Core Wars textprocessor
		INCLUDE CW_DEBUG.INC		; Mars system debugger

;-----------------------------------------
; -------------------------------------- |
; |	    Main part of program       | |
; -------------------------------------- |
;-----------------------------------------

;---------------------------------------
;	   Start of execution	       |
;---------------------------------------
START:		MOVE	DS, MYDATA
		MOVE	SS, MYSTACK		; what kind of monitor ?
		MOVE	ES, 0B800H	; AL=2 OR 3 , 25*80 , EGA CGA
		BVIDEO	VID_GETMODE
		CMP	AL, 07		; 25*80  TTL Monochrome , HERCULES
		JNZ	GO_SOF_01
		MOVE	ES, 0B000H
GO_SOF_01:
		MOV	AL, 0		;
		XOR	CX, CX		; clear screen
		MOV	DH, 24		;
		MOV	DL, 79		;
		MOV	BH, 00000111B	;
		BVIDEO	VID_SCROLL_UP	;

		MOVE	SCR_SEGM, ES		; save for addressing segments
		MOV	SG_IN_ARENA, NO 	; nothing in arena
		MOV	ARENA_RESET, YES	; automatical reset at first
		MOV	Q_LE_MAX, 64		; 32 branches of one side
		MOV	NR_OF_STEPS_HI, 9	; exit after 600000 steps
		MOV	NR_OF_STEPS_LO, 10176	;
		MOV	DOWN_COUNT, YES 	; default is counting down
		MOV	CS:STATUS, YES		; default is show state
		MOV	DIE_ON_ENEMY_WD, NO	; default is execute it
		MOV	CS:DEBUG, NO		; default is no debug
		MOV	RANDOM_POS, YES 	; default is random start pos's
		MOV	GRAPHIC_DISPLAY, NO
		MOV	OLD_DISP_GRAPH, NO   ;(so as to reread ARENA first)
		MOV	PL_AT_A_TIME[0], 1	   ; default is 1
		MOV	PL_AT_A_TIME[2], 1	   ;
		MOV	SICK_BATTLE_P[0], YES	; at first both battle program
		MOV	SICK_BATTLE_P[2], YES	; are sick (don't exist)
		MOV	EXIST_FILE[0], NO	   ;
		MOV	EXIST_FILE[2], NO	   ; don't exist
		CALL	CLS
		CUR_SIZE 16, 0			; invisible cursor
		WOPEN	M_MENU
		MOV	DI, OPT_FIRST	; first highlighted option
		CALL	LIGHT_MM

	       ;=======================
LOOP_MENU_000:	KEYBRD	KBD_GETABUTTON
		CMP	AH, KEY_LEFT
		JNZ	GO_MMENU_01
		JMP	LEFT_PRESSED
GO_MMENU_01:	CMP	AH, KEY_RIGHT
		JNZ	GO_MMENU_02
		JMP	RIGHT_PRESSED
GO_MMENU_02:	CMP	AH, KEY_ENTER
		JNZ	GO_MMENU_03
		JMP	ENTER_PRESSED
GO_MMENU_03:	JMP	LOOP_MENU_000

	       ;=======================
LEFT_PRESSED:	CALL	UNLIGHT_MM
		ADD	DI, NR_OF_OPTIONS-1
		ROLL	DI, NR_OF_OPTIONS
		CMP	DI, OPT_STOP
		JNZ	GO_MENU_01
		DEC	DI
GO_MENU_01:	CALL	LIGHT_MM
		JMP	LOOP_MENU_000

	       ;=======================
RIGHT_PRESSED:	CALL	UNLIGHT_MM
		INC	DI
		ROLL	DI, NR_OF_OPTIONS
		CMP	DI, OPT_STOP
		JNZ	GO_MENU_02
		INC	DI
GO_MENU_02:	CALL	LIGHT_MM
		JMP	LOOP_MENU_000

	       ;=======================
ENTER_PRESSED:	CMP	DI, OPT_EXIT
		JNZ	GO_OPT_START
		CALL	UNLIGHT_MM
		JMP	MYPROG_EXIT

GO_OPT_START:  ;----------------------
		CMP	DI, OPT_START
		JZ	GO_OPST_000
		JMP	GO_OPT_FIRST
GO_OPST_000:
		MOV	ARENA_RESET, NO
		CALL	UNLIGHT_MM
		MOV	DI, OPT_STOP
		CALL	LIGHT_MM
		CMP	SG_IN_ARENA, YES
		JNZ	NEED_INIT
		JMP	GO_OPST_00
NEED_INIT:	MOV	IS_SICK_B_P, NO 	; doesn't initalize the
		CMP	SICK_BATTLE_P[0], YES	; ARENA, if any Battle-Program
		JNZ	GO_OPST_0001		; is sick for REDCODE
		CALL	SAVE_SCREEN_02
		MESSAGE FIRST_SICK_STR
		CALL	LOAD_SCREEN_02
		MOV	IS_SICK_B_P, YES
GO_OPST_0001:	CMP	SICK_BATTLE_P[2], YES
		JNZ	GO_OPST_0002
		CALL	SAVE_SCREEN_02
		MESSAGE SECOND_SICK_STR
		CALL	LOAD_SCREEN_02
		MOV	IS_SICK_B_P, YES
GO_OPST_0002:	CMP	IS_SICK_B_P, YES
		JNZ	GO_OPST_0003
		JMP	OPT_ST_RET		; any is sick
GO_OPST_0003:	MOV	SG_IN_ARENA, YES	; both is healthly
		CALL	MARS_INIT
		CALL	CLS
GO_OPST_00:	CMP	BOTH_DIED, YES		; doesn't run MARS,
		JNZ	GO_OPST_01		; if both b-p are died,
		CALL	SAVE_SCREEN_02		;
		MESSAGE NO_LIVE_BP_STR		;
		CALL	LOAD_SCREEN_02		;
		CMP	CS:DEBUG, YES		; but may DEBUG after all
		JNZ	GO_OPST_001
		CALL	MARS_DEBUG
GO_OPST_001:	JMP	OPT_ST_RET
GO_OPST_01:	MOV	CS:ENTER_PRESS, NO
		CALL	REREAD_ARENA
		CMP	GRAPHIC_DISPLAY, YES	; open Herc graph if need
		JNZ	DONT_OPEN
		call	grafopen
DONT_OPEN:	CALL	STEAL_INT		; steal 09h keyboard interrupt
LOOP_MARSCALL:	CMP	CS:DEBUG, YES
		JNZ	GO_OPTS_02
		CALL	RECONS_INT
		CALL	MARS_DEBUG		; DEBUG if need
		CMP	CS:ENTER_PRESS, YES
		JZ	MARS_NOT_NEED
		CALL	STEAL_INT
GO_OPTS_02:	CALL	MARS			; one step with MARS
		CMP	CS:ENTER_PRESS, YES
		JNZ	LOOP_MARSCALL		; and more, if no ENTER-press
		CALL	RECONS_INT
MARS_NOT_NEED:	CMP	GRAPHIC_DISPLAY, YES	; close Herc graph if need
		JNZ	OPT_ST_RET
		call	grafclose
OPT_ST_RET:
		MOV	DI, OPT_STOP
		CALL	UNLIGHT_MM
		MOV	DI, OPT_START
		CALL	LIGHT_MM
		JMP	LOOP_MENU_000

GO_OPT_FIRST:  ;----------------------
		CMP	DI, OPT_FIRST
		JZ	GO_OF_00
		JMP	GO_OPT_SECOND
GO_OF_00:	CALL	SAVE_SCREEN_01
		WOPEN	F_SUBM
		CALL	SAVE_SCREEN_02
GO_OF_33:	MOV	CURR_PL, 0
		MOV	NAME_PTR, 0
		MOV	NAME_POS, 25
		MOV	CODE_PTR, 0
		CALL	REDCODE
GO_OF_01:	CALL	LOAD_SCREEN_01
		JMP	LOOP_MENU_000

GO_OPT_SECOND: ;----------------------
		CMP	DI, OPT_SECOND
		JZ	GO_OS_00
		JMP	GO_OPT_OPTION
GO_OS_00:	CALL	SAVE_SCREEN_01
		WOPEN	F_SUBM
		CALL	SAVE_SCREEN_02
GO_OS_33:	MOV	CURR_PL, 2
		MOV	NAME_PTR, 9
		MOV	NAME_POS, 34
		MOV	CODE_PTR, CODE_BUFF_MAX
		CALL	REDCODE
GO_OS_01:	CALL	LOAD_SCREEN_01
		JMP	LOOP_MENU_000

GO_OPT_OPTION: ;----------------------			;
		CMP	DI, OPT_OPTION			;
		JZ	GO_MENU_09			; option (2.)
		JMP	GO_MENU_07			;
	       ;......................			;  submenu
GO_MENU_09:	pusham					 ;
		CALL	SAVE_SCREEN_01			;
		WOPEN	O_SUBM				;
		CALL	SAVE_SCREEN_02			;
		MOV	DI, O_SUBM_PTR			;
							;
LOOP_OP_OPT_00: PUSH	DI				;
							;
		CUR_POS OSM_LPOS[0], OSM_RPOS[0]	;
		CMP	ARENA_RESET, YES		;
		JNZ	GO_OPT_20			;
		WRSTR	OK_STR				;
							;
GO_OPT_20:	CUR_POS OSM_LPOS[1], OSM_RPOS[1]	;
		CMP	CS:DEBUG, YES			;
		JNZ	GO_OPTN_21			;
		WRSTR	ON_STR				;
		JMP	GO_OPTN_22			;
GO_OPTN_21:	WRSTR	OFF_STR 			;
GO_OPTN_22:						;
		CUR_POS OSM_LPOS[2], OSM_RPOS[2]	;
		CMP	DIE_ON_ENEMY_WD, YES		;
		JNZ	GO_OPTN_23			;
		WRSTR	ON_STR				;
		JMP	GO_OPTN_24			;
GO_OPTN_23:	WRSTR	OFF_STR 			;
GO_OPTN_24:						;
		CUR_POS OSM_LPOS[7], OSM_RPOS[7]	;
		CMP	CS:STATUS, YES			;
		JNZ	GO_OPTN_25			;
		WRSTR	ON_STR				;
		JMP	GO_OPTN_26			;
GO_OPTN_25:	WRSTR	OFF_STR 			;
GO_OPTN_26:						;
		CUR_POS OSM_LPOS[6], OSM_RPOS[6]	;
		CMP	DOWN_COUNT, YES 		;
		JNZ	GO_OPTN_27			;
		WRSTR	ON_STR				;
		JMP	GO_OPTN_28			;
GO_OPTN_27:	WRSTR	OFF_STR 			;
GO_OPTN_28:						;
		CUR_POS OSM_LPOS[8], OSM_RPOS[8]	;
		CMP	GRAPHIC_DISPLAY, YES		;
		JNZ	GO_OPTN_29			;
		WRSTR	ON_STR				;
		JMP	GO_OPTN_30			;
GO_OPTN_29:	WRSTR	OFF_STR 			;
GO_OPTN_30:						;
		CUR_POS OSM_LPOS[5], OSM_RPOS[5]	;
		CMP	RANDOM_POS, YES 		;
		JNZ	GO_OPTN_35			;
		WRSTR	RANDOM_STR			;
		JMP	GO_OPTN_32			;
GO_OPTN_35:	WRSTR	FACING_STR			;
GO_OPTN_32:						;
		MOV	AL, OSM_LPOS[4] 		;
		XOR	AH, AH				;
		MOV	DI, AX				;
		SHL	DI, 1				;
		shl    di,1
		shl    di,1
		ADD	DI, AX				;
		ADD	DI, AX				;
		SHL	DI, 1				;
		shl    di,1
		shl    di,1
		shl    di,1
		MOV	AL, OSM_RPOS[4] 		;
		XOR	AH, AH				;
		ADD	DI, AX				;
		ADD	DI, AX				;
		WRDWNUM_2SCR NR_OF_STEPS_HI, NR_OF_STEPS_LO, DI
		MOV	AL, OSM_LPOS[3] 		;
		XOR	AH, AH				;
		MOV	DI, AX				;
		SHL	DI, 1				;
		shl    di,1
		shl    di,1
		ADD	DI, AX				;
		ADD	DI, AX				;
		SHL	DI, 1				;
		shl    di,1
		shl    di,1
		shl    di,1
		MOV	AL, OSM_RPOS[3] 		;
		XOR	AH, AH				;
		ADD	DI, AX				;
		ADD	DI, AX				;
		SHR	Q_LE_MAX, 1			;
		WRNUM_2SCR Q_LE_MAX, DI 		;
		SHL	Q_LE_MAX, 1			;
							;
		POP	DI				;
		HANDLE_SM O_SUBM			;
		MOV	DI, O_SUBM_PTR			;
		JNC	GO_OPTN_00			;
		JMP	GO_OPTN_EXIT			;
	       ;......................			;
GO_OPTN_00:						;
		CMP	WINDOW_MOVED, YES		;
		JNZ	GO_OPTN_01			;
		CALL	LOAD_SCREEN_01			;
		WOPEN	O_SUBM				;
		CALL	SAVE_SCREEN_02			;
		JMP	LOOP_OP_OPT_00			;
GO_OPTN_01:						;
		CMP	DI, 1				;
		JNZ	GO_OPTN_02			;
		MOV	SG_IN_ARENA, NO 		;
		MOV	ARENA_RESET, YES		;
		CALL	CLS				;
		CALL	SAVE_SCREEN_01			;
		WOPEN	O_SUBM				;
		CALL	SAVE_SCREEN_02			;
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_02:						;
		CMP	DI, 2				;
		JNZ	GO_OPTN_03			;
		INC	CS:DEBUG			;
		AND	CS:DEBUG, 1			;
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_03:						;
		CMP	DI, 3				;
		JNZ	GO_OPTN_04			;
		INC	DIE_ON_ENEMY_WD 		;
		AND	DIE_ON_ENEMY_WD, 1		;
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_04:						;
		CMP	DI, 4				;
		JNZ	GO_OPTN_05			;
GO_OPTN_31:	ADD	OSM_RPOS[3], 2			;
		CUR_POS OSM_LPOS[3], OSM_RPOS[3]	;
		WRSTR	BLANK_BYTE_STR			;
		CUR_POS OSM_LPOS[3], OSM_RPOS[3]	;
		SUB	OSM_RPOS[3], 2			;
		LEA	DX, BYTE_STR_BUFF		;
		DOSCALL DOS_STRDSTR			;
		CUR_SIZE 16, 0				;
		CMP	BYTE_STR_BUFF[1], 0		;
		JZ	GO_OPTN_31			;
		LEA	BX, BYTE_STR			;
		SUB	BX, OFFSET PROG 		;
		CALL	LD_NM_2AX			;
		JNZ	GO_OPTN_31			;
		CMP	AX, 64				;
		JG	GO_OPTN_31			;
		CMP	AX, 0				;
		JNG	GO_OPTN_31			;
		SHL	AX, 1				;
		MOV	Q_LE_MAX, AX			;
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_05:						;
		CMP	DI, 5				;
		JNZ	GO_OPTN_06			;
GO_OPTN_41:	CUR_POS OSM_LPOS[4], OSM_RPOS[4]	;
		WRSTR	BLANK_DWNUM_STR 		;
		CUR_POS OSM_LPOS[4], OSM_RPOS[4]	;
		LEA	DX, DWNUM_STR_BUFF		;
		DOSCALL DOS_STRDSTR			;
		CUR_SIZE 16, 0				;
		CMP	DWNUM_STR_BUFF[1], 0		;
		JZ	GO_OPTN_41			;
		LEA	BX, DWNUM_STR			;
		SUB	BX, OFFSET PROG 		;
		CALL	LD_DWNM_2DXAX			;
		JNZ	GO_OPTN_41			;
		CMP	DX, 9				;
		JG	GO_OPTN_41			;
		CMP	DX, 0				;
		JNZ	GO_OPTN_42			;
		CMP	AX, 0				;
		JZ	GO_OPTN_41			;
GO_OPTN_42:	MOV	BP, AX				;
		MOVDW	NR_OF_STEPS_HI, NR_OF_STEPS_LO, DX, BP
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_06:						;
		CMP	DI, 7				;
		JNZ	GO_OPTN_07			;
		INC	DOWN_COUNT			;
		AND	DOWN_COUNT, 1			;
		JMP	LOOP_OP_OPT_00			;
	       ;......................			;
GO_OPTN_07:						;
		CMP	DI, 8				;
		JNZ	GO_OPTN_08			;
		INC	CS:STATUS			;
		AND	CS:STATUS, 1			;
		JMP	LOOP_OP_OPT_00			;
GO_OPTN_08:						;
		CMP	DI, 9				;
		JNZ	GO_OPTN_09			;
		CMP	SCR_SEGM, 0B000H		;
		JZ	GO_OPTN_081			;
		MESSAGE NOT_HERC_STR			;
		JMP	GO_OPTN_09			;
GO_OPTN_081:	INC	GRAPHIC_DISPLAY 		;
		AND	GRAPHIC_DISPLAY, 1		;
		JMP	LOOP_OP_OPT_00			;
GO_OPTN_09:						;
		CMP	DI, 6				;
		JNZ	GO_OPTN_10			;
		INC	RANDOM_POS			;
		AND	RANDOM_POS, 1			;
		JMP	LOOP_OP_OPT_00			;
GO_OPTN_10:						;
		JMP	LOOP_OP_OPT_00			;
GO_OPTN_EXIT:						;
		MOV	O_SUBM_PTR, DI			;
		popam					 ;
		CALL	LOAD_SCREEN_01			;
							;
GO_MENU_07:
		JMP	LOOP_MENU_000


MYPROG_EXIT:
		CALL	CLS				; exit corewar
		WOPEN	MESS_WIND
		CUR_POS MESS_POS[0], MESS_POS[1]
		WRSTR	GOODBYE_STR			; version number
		CUR_POS 17, 0				; in message
		CUR_SIZE 0, 7
		DOSCALL DOS_EXITPRG

MYPROG		ENDS



;------------------------------------------------------------------------------
;		      *****   MYDATA SEGMENT   *****			      |
;------------------------------------------------------------------------------
MYDATA		SEGMENT PUBLIC	'MYDATA'

NO_WINNER_STR	DB	"THERE'S NO WINNER.$"
IS_WINNER_STR	DB	"THE WINNER IS THE BATTLE-PROGRAM NAMED $"
ALSO_DIED_STR	DB	", DIED ALSO.$"
NO_LIVE_BP_STR	DB	"THERE'S NO LIVING BATTLE-PROGRAM IN THE ARENA.     $"
FIRST_SICK_STR	DB	"FIRST BATTLE PROGRAM IS UNEATABLE FOR REDCODE.     $"
SECOND_SICK_STR DB	"SECOND BATTLE PROGRAM IS UNEATABLE FOR REDCODE.    $"
NOT_HERC_STR	DB	"*** FATAL ***   IT'S NOT A HERCULES MONITOR.       $"
GOODBYE_STR	DB	"COREWARS VERSION 1.0  BY PETER CSURGAY I/2 1990.   $"
NO_FILE_STR	DB	"CAN'T FIND BATTLE PROGRAMS IN THE CURRENT DIRECTORY$"
FINE_STR	DB	"THIS FILE MAY BE A BATTLE-PROGRAM.                 $"
EXIST_YET_STR	DB	"DO YOU WANT TO OVERWRITE THE EXISTING FILE ?       $"
WHAT_SAVE_STR	DB	"WHAT DO YOU THINK I SHOULD SAVE ?                  $"
F_NO_EXIST_STR	DB	"PERHAPS YOU WANT TO CREATE A NEW BATTLE-PROGRAM.   $"
FILE_2_LONG_STR DB	"THIS FILE IS TOO LENGHT TO BE A BATTLE-PROGRAM.    $"
LINE_2_LONG_STR DB	"THIS FILE HAS TOO LONG LINES.                      $"
NO_EXT_STR	DB	"A BATTLE-PROGRAM HASN'T GOT ANY EXTENSION.         $"
HIGHER_VERS_STR DB	"MAYBE IN THE HIGHER VERSIONS...                    $"
BAD_FSPEC_STR	DB	"*** FATAL ***   INVALID MS-DOS FILENAME.           $"
NONEINPROG_STR	DB	"WHAT SHOULD I PASS TO THE REDCODE ASSEMBLER ?      $"
N_MORE_ROOM_STR DB	"THERE'S NO ROOM FOR MORE CHARACTERS.               $"
ISNT_START_STR	DB	"MISSING 'START' LABEL.                             $"
ISNT_END_STR	DB	"MISSING 'END' LABEL.                               $"
NOT_COMMAND_STR DB	"MISSING REGULAR THREE LETTERS COMMAND.             $"
NOT_NUMB_STR	DB	"MISSING REGULAR INTEGER.                           $"
NO_SUCH_L_STR	DB	"UNIDENTIFIED LABEL.                                $"

MAINMENU_STR	DB	' имммммммммммммммммммм╩ зддддддддбддддддддбддддддддбддддддддбддддддддбдддддддд© '
		DB	' ╨ mousesoft presents ╨ Ё       Ё       Ё  MARS  Ё  CONT  Ё  STOP  Ё  EXIT  Ё '
		DB	' ╨   CORE WARS 1990   ╨ Ё  first Ё second Ё SET UP ЁXECUTIONЁXECUTIONЁCOREWARSЁ '
		DB	' хмммммммммммммммммммм╪ юддддддддаддддддддаддддддддаддддддддаддддддддадддддддды '
M_MENU		DW	0, 0, 4, 80, 1, OFFSET MAINMENU_STR

F_SUBMENU_STR	DB	'здддддддддддддддддддд©'
		DB	'Ё FILE               Ё'
		DB	'Ё FIND               Ё'
		DB	'Ё EDIT               Ё'
		DB	'Ё SAVE               Ё'
		DB	'Ё STEPS AT A TIME    Ё'
		DB	'юдддддддддддддддддддды'
; OPTION_PTR, LINE, COLUMN, YSIZE, XSIZE, NR_OF_OPT'S, BEGIN_OF_TABLE, POS'S...
F_SUBM_PTR	DW	1
F_SUBM		DW	4, 23, 7, 22, 5, OFFSET F_SUBMENU_STR
FSM_LPOS	DB	5, 6, 7, 8, 9			  ;
FSM_RPOS	DB	31, 0, 0, 0, 43 		  ; LINE & ROW OF OPTS

O_SUBMENU_STR	DB	'зддддддддддддддддддддддддддд©'
		DB	'Ё RESET ARENA               Ё'
		DB	'Ё DEBUG         (ESC)       Ё'
		DB	'Ё DIE ON ENEMY WORD         Ё'
		DB	'Ё MAX LENGHT OF QUEUE       Ё'
		DB	'Ё NUMBER OF STEPS           Ё'
		DB	'Ё START POSITIONS           Ё'
		DB	'Ё COUNTING DOWN             Ё'
		DB	'Ё STATE          (F1)       Ё'
		DB	'Ё GRAPHIC DISPLAY           Ё'
		DB	'юддддддддддддддддддддддддддды'
O_SUBM_PTR	DW	1
O_SUBM		DW	4, 41, 11, 29, 9, OFFSET O_SUBMENU_STR
OSM_LPOS	DB	5, 6, 7, 8, 9, 10, 11, 12, 13
OSM_RPOS	DB	67, 65, 65, 63, 62, 62, 65, 65, 65

TEXTP_STR	DB	'зддддддддддддддддбддддддддддддддбдддддддддддбддддддддддддбддддддддддддддддддд©'
		DB	'Ё FILE:          Ё LENGHT:      Ё POS:      Ё CHAR:      Ё MODE:             Ё'
		DB	'цддддддддддддддддаддддддддддддддадддддддддддаддддддддддддаддддддддддддддддддд╢'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'Ё                                                                            Ё'
		DB	'юдддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддды'
		DW	?
TEXTP		DW	4, 1, 21, 78, 1, OFFSET TEXTP_STR
		DB	?, ?
TEXTP_LPOS	DB	5, 5, 5, 5, 5
TEXTP_RPOS	DB	9, 27, 39, 52, 66

FF_WIND_STR	DB	'здддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддд©'
		DB	'Ё       BATTLE PROGRAM FILES (WITHOUT EXTENSION) IN THE CURRENT DIRECTORY      Ё'
		DB	'цдддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддд╢'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'Ё                                                                              Ё'
		DB	'юдддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддды'
		DW	?
FF_WIND 	DW	4, 0, 21, 80, 1, OFFSET FF_WIND_STR
		DB	?, ?
FF_WIND_LPOS	DB	?
FF_WIND_RPOS	DB	?

DEB_WINA_STR	DB	' здбдддддбддддддддддддддд©'
		DB	' Ё Ё ADR Ё   MARS WORD   Ё'
		DB	' цдедддддеддддддддддддддд╢'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' Ё Ё     Ё               Ё'
		DB	' юдадддддаддддддддддддддды'
DEB_W_A1	DW	4, 0, 20, 26, 1, OFFSET DEB_WINA_STR
		DB	?, ?
DEB_W_A1_LPOS	DB	5, 5, 5, 5, 5
DEB_W_A1_RPOS	DB	2, 4, 10, 14, 20

DEB_W_A2	DW	4, 40, 20, 26, 1, OFFSET DEB_WINA_STR
		DB	?, ?
DEB_W_A2_LPOS	DB	5, 5, 5, 5, 5
DEB_W_A2_RPOS	DB	42, 44, 50, 54, 60

DEB_W_A3	DW	4, 26, 20, 26, 1, OFFSET DEB_WINA_STR
		DB	?, ?
DEB_W_A3_LPOS	DB	5, 5, 5, 5, 5
DEB_W_A3_RPOS	DB	28, 30, 36, 40, 46

DEB_W_A4	DW	4, 52, 20, 26, 1, OFFSET DEB_WINA_STR
		DB	?, ?
DEB_W_A4_LPOS	DB	5, 5, 5, 5, 5
DEB_W_A4_RPOS	DB	54, 56, 62, 66, 72

DEB_WINQ_STR	DB	'здбддд©'
		DB	'Ё Ё Q Ё'
		DB	'цдаддд╢'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'Ё     Ё'
		DB	'юддддды'

DEB_W_Q1	DW	4, 26, 20, 7, 1, OFFSET DEB_WINQ_STR
		DB	?, ?

DEB_W_Q2	DW	4, 33, 20, 7, 1, OFFSET DEB_WINQ_STR
		DB	?, ?

DEB_W_Q3	DW	4, 66, 20, 7, 1, OFFSET DEB_WINQ_STR
		DB	?, ?

DEB_W_Q4	DW	4, 73, 20, 7, 1, OFFSET DEB_WINQ_STR
		DB	?, ?


MESS_WINDOW	DB	'здддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддд©'
		DB	'Ё MESSAGE:                                                           Ё'
		DB	'юдддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддддды'
MESS_WIND_PTR	DW	1
MESS_WIND	DW	14, 5, 3, 70, 1, OFFSET MESS_WINDOW
MESS_POS	DB	15, 18

NUM_IN_STR	DB	'здддддддддддддд©'
		DB	'ЁNUMBER:       Ё'
		DB	'юдддддддддддддды'
NUM_IN_PTR	DW	1
NUM_IN		DW	20, 32, 3, 16, 1, OFFSET NUM_IN_STR
NUM_IN_POS	DB	21, 41
NUM_IN_WIROW	DW	6, 32, 58
NUM_IN_INROW	DB	15, 0, 41, 0, 67


adat		db	4	dup(?)

    pepita     db    00000000b
	       db    00101010b
	       db    00010101b
	       db    00101010b

    tele       db    00000000b
	       db    01111111b
	       db    01111111b
	       db    01111111b

    URES       DB    0, 0, 0, 0

KEYCODE 	DW	?

A_DUMP_START	DW	?
Q_DUMP_START	DW	?
Q_DUMP_END	DW	?
DUMP_PLAYER	DW	?
A_D_S_PR1	DW	?
A_D_S_PR2	DW	?
MAN_DEB_WIN	DW	0	; both-debug first
DEBUG_START	DW	0	;
		DW	16
		DW	32
SIGN		DB	'   ';
BOTH_DEB	DB	1

MENU_BEGIN	EQU	(80+25)*2	; on the chr screen

SCR_SEGM	DW	?

SCREEN_01_LE	EQU	25*80
SCREEN_01	DW	SCREEN_01_LE DUP (?)
SCREEN_02_LE	EQU	25*80
SCREEN_02	DW	SCREEN_02_LE DUP (?)
GRAPH_SCREEN_LE EQU	4000H
GRAPH_SCREEN	DW	GRAPH_SCREEN_LE DUP (?)

ON_STR		DB	' ON$'
OFF_STR 	DB	'OFF$'
OK_STR		DB	'Ш$'
RANDOM_STR	DB	'RANDOM$'
FACING_STR	DB	'FACING$'

DIE_ON_ENEMY_WD DB	?
ARENA_RESET	DB	?
SG_IN_ARENA	DB	?
DOWN_COUNT	DB	?
RANDOM_POS	DB	?
BOTH_DIED	DB	?
GRAPHIC_DISPLAY DB	?
OLD_DISP_GRAPH	DB	?
IS_SICK_B_P	DB	?
SICK_BATTLE_P	DW	2 DUP (?)

BLANK_NAME_STR	DB	'        $'
BLANK_SPEC_STR	DB	'         $'
BLANK_LINE_STR	DB	'                                                             $'

INT_HI		DW	?
INT_LO		DW	?

;---------------
;    REDCODE   |
;---------------
CODE_BUFF_MAX	EQU	50

CODE_BUFF	DW	4*CODE_BUFF_MAX DUP (?)   ; for the first b-program
		DW	4*CODE_BUFF_MAX DUP (?)   ; for the second
		ORG	CODE_BUFF
CODE_BUFF_B	DB	8*CODE_BUFF_MAX*2 DUP (0)
		DB	8*CODE_BUFF_MAX*2 DUP (0)

CODE_PTR	DW	?
ARENA_PTR1	DW	?
ARENA_PTR2	DW	?

LAST_LINE	DW	?
LINE_COUNTER	DW	?

NEGATIVE	DB	?

PROG_NAME	DB	'first   $'
		DB	'second  $'

EXIST_FILE	DW	2 DUP (NO)

NAME_PTR	DW	?
NAME_POS	DB	?

PROG_SPEC_BUFF	DB	9, 0
PROG_SPEC	DB	9 DUP (?)

FCB_SEARCH	FCB	< 0, '*', '   ' >

WORK_DTA	DB	40 DUP (?)

NR_OF_BPs	DW	?
BPs_PTR 	DW	?
NEXT_FILE_LPOS	DB	?
NEXT_FILE_RPOS	DB	?

PROG_BUFF_MAX	EQU	2000

PROG_BUFF	DW	PROG_BUFF_MAX,0
PROG		DB	PROG_BUFF_MAX DUP (?)

HANDLE		DW	?

COMMANDS	DB	'DAT MOV ADD SUB JMP JMZ JMN DJN CMP SPL PCT '
END_L		DB	'END'
START_L 	DB	'START'
AD_MODE_STR	DB	'# @<'

LABEL_MAX	EQU	100

LABEL_DB	DW	?
LABEL_LENGHT	DB	LABEL_MAX DUP (?)
LABELS		DB	LABEL_MAX DUP (16 DUP (?))
LABEL_VALUE	DB	LABEL_MAX DUP (?)

LINE_SIZES	DW	LABEL_MAX DUP (?)
NR_OF_LINES	DW	?


;---------------
;     TEXT     |
;---------------
MAX_OF_CHARS	DW	?
NR_OF_CHARS	DW	2 DUP (?)
NEED_CLEAR_TEXT DB	?
WINDOW_MOVED	DB	?
INSERT		DB	?
INSERT_STR	DB	'INSERT $'
REPLACE_STR	DB	'REPLACE$'
PROG_PTR	DW	?	; Pointer to write into PROG
PROG_PTR_	DW	2 DUP (0)	;
PROG_PTR2	DW	?	; Second pointer to write into PROG
PROG_PTR2_	DW	2 DUP (0)	;
PROG_WBE	DW	?	; Edit window begin at PROG
PROG_WBE_	DW	2 DUP (0)	;
PROG_WEN	DW	?	; Edit window end at PROG
PROG_WEN_	DW	2 DUP (0)	;
PROG_WBE2	DW	?	; Has the PROG_WBE changed ?
PROG_WBE2_	DW	2 DUP (0)	;
TAB_COUNT	DW	?

PROGTEXT	DB	PROG_BUFF_MAX DUP (?)
		DB	PROG_BUFF_MAX DUP (?)
PROGTEXT_PTR	DW	0, PROG_BUFF_MAX	; begins in PROGTEXT
PROGTEXT_LE	DW	2 DUP (?)		; lenght of PROGTEXTs


;---------------
;     MARS     |
;---------------
CURR_PL 	DW	?
PL_AT_A_TIME	DW	2 DUP (?)
C_PL_Xth_TIME	DW	?

MYPC		DW	?
A_MYPC		DW	?	; 8*MYPC

NR_OF_STEPS_HI	DW	?
NR_OF_STEPS_LO	DW	?
STEPS_COUNT_HI	DW	?
STEPS_COUNT_LO	DW	?


STARTS		DW	?	; for the first b-p
		DW	?	; for the second

INSTR_REG	DW	4 DUP (?)	; one MARS-WORD

MW_OWNER	DW	?
PCT_STATUS	DB	?
CM_CODE 	DB	?
A_EO_LOC	DW	?
B_EO_LOC	DW	?
A_EO_FIELD	DW	?
B_EO_FIELD	DW	?
A_AD_MODE	DB	?
B_AD_MODE	DB	?

PR_OWN		DW	0, 0
PR_OWN_BASE	DW	0, 0

Q_LE_MAX_MAX	EQU	128
Q_LE_MAX	DW	?
QUEUE		DW	2 DUP (Q_LE_MAX_MAX DUP (?))
Q_BEGIN 	DW	2 DUP (?)
Q_LE		DW	2 DUP (?)
Q_PTR		DW	2 DUP (?)

BATTLE_P_ALIVE	DW	?
		DW	?

WIN_STR_OUT_YET DB	?

CRLF_STR	DB	CR,LF,'$'
BLANK_BYTE_STR	DB	'   $'
BYTE_STR_BUFF	DB	3, 0
BYTE_STR	DB	4 DUP (?), '$'
BLANK_NUM_STR	DB	'      $'
NUM_		DB	'     $'
NUM_STR_BUFF	DB	6, 0
NUM_STR 	DB	7 DUP (?), '$'
BLANK_DWNUM_STR DB	'       $'
DWNUM_		DB	'      $'
DWNUM_STR_BUFF	DB	7, 0
DWNUM_STR	DB	8 DUP (?), '$'

MYDATA		ENDS

MYSTACK 	SEGMENT PARA	STACK
STACK_AREA	DW	100H DUP (?)
MYSTACK 	ENDS


		END	ENTRY

