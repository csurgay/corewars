
;-----------------------------------------------
;	       Constants		       |
;-----------------------------------------------
YES		EQU	1	; logical values
NO		EQU	0	;


;-----------------------------------------------
;	     Macrodefinitions		       |
;-----------------------------------------------
popam  macro
	       pop ax
	       pop bx
	       pop cx
	       pop dx
	       pop di
	       pop si
	       pop bp
       endm

pusham macro
	       push bp
	       push si
	       push di
	       push dx
	       push cx
	       push bx
	       push ax

       endm
;------------------------------------------------------------------------------
;
; Moves a word to another
; ============
;
;	It smashes : AX

MOVE		MACRO	WHERE, WHAT
			MOV	AX, WHAT
			MOV	WHERE, AX
		ENDM

;------------------------------------------------------------------------------
;
; Moves a byte to another
; ============
;
;	It smashes : AX

MOVEB		MACRO	WHERE, WHAT
			MOV	AL, WHAT
			MOV	WHERE, AL
		ENDM

;------------------------------------------------------------------------------
;
; Moves a double word to another
; ===================
;
;	It smashes : AX

MOVDW		MACRO	WHERE_H, WHERE_L, WHAT_H, WHAT_L
			MOV	AX, WHAT_L
			MOV	WHERE_L, AX
			MOV	AX, WHAT_H
			MOV	WHERE_H, AX
		ENDM

;------------------------------------------------------------------------------
;
; Add a word to another
; ==========
;
;	It smashes : AX

ADDW		MACRO	WHERE, WHAT
			MOV	AX, WHAT
			ADD	WHERE, AX
		ENDM

;------------------------------------------------------------------------------
;
; Add a byte to another
; ==========
;
;	It smashes : AX

ADDB		MACRO	WHERE, WHAT
			MOV	AL, WHAT
			ADD	WHERE, AL
		ENDM

;------------------------------------------------------------------------------
;
; Add a double word to another
; =================
;
;	It smashes : AX

ADDDW		MACRO	WHERE_HI, WHERE_LO, WHAT_HI, WHAT_LO
			MOV	AX, WHAT_LO
			ADD	WHERE_LO, AX
			MOV	AX, WHAT_HI
			ADC	WHERE_HI, AX
		ENDM

;------------------------------------------------------------------------------
;
; Sub a word from another
; ==========
;
;	It smashes : AX

SUBW		MACRO	WHERE, WHAT
			MOV	AX, WHAT
			SUB	WHERE, AX
		ENDM

;------------------------------------------------------------------------------
;
; Sub a byte from another
; ==========
;
;	It smashes : AX

SUBB		MACRO	WHERE, WHAT
			MOV	AL, WHAT
			SUB	WHERE, AL
		ENDM

;------------------------------------------------------------------------------
;
; Sub a double word from another
; =================
;
;	It smashes : AX

SUBDW		MACRO	WHERE_HI, WHERE_LO, WHAT_HI, WHAT_LO
			MOV	AX, WHAT_LO
			SUB	WHERE_LO, AX
			MOV	AX, WHAT_HI
			SBB	WHERE_HI, AX
		ENDM

;------------------------------------------------------------------------------
;
; If  WHAT > TO_WHAT  then  WHAT <= WHAT - TO_WHAT    ( rolled queue )
;
;	It smashes : AX

ROLL		MACRO	WHAT, TO_WHAT
		LOCAL	GO_ON
			MOV	AX, TO_WHAT
			CMP	WHAT, AX
			JL	GO_ON
			SUB	WHAT, AX
GO_ON:			NOP
		ENDM

;------------------------------------------------------------------------------
;
; Compares two words , ZF if equals
; ==================
;
;	It smashes : AX

COMP		MACRO	WHAT, TO_WHAT
			MOV	AX, TO_WHAT
			CMP	WHAT, AX
		ENDM

;------------------------------------------------------------------------------
;
; Compares two bytes , ZF if equals
; ==================
;
;	It smashes : AX

COMPB		MACRO	WHAT, TO_WHAT
			MOV	AL, TO_WHAT
			CMP	WHAT, AL
		ENDM

;------------------------------------------------------------------------------
;
; Writes a word to the screen in decimal
;	   ==================
;
;	Uses the  NUM_ DB '     $'  in the DATA segm

WRNUM_2SCR	MACRO	WHAT, WHERE
			PUSH	AX
			MOV	AX, WHAT
			MOV	DI, WHERE
			CALL	WRAX2NUM_
			MOVE	ES, SCR_SEGM
			MOVEB	ES:[DI], NUM_[0]
			MOVEB	ES:[DI+2], NUM_[1]
			MOVEB	ES:[DI+4], NUM_[2]
			MOVEB	ES:[DI+6], NUM_[3]
			MOVEB	ES:[DI+8], NUM_[4]
			MOVE	ES, MYARENA
			POP	AX
		ENDM

;------------------------------------------------------------------------------
;
; Writes the number contains AX to the NUM_
;			     ==============
;
;	It needs an    NUM_  DB  '     $'    in the DATA segment
;	Call it with the  WRNUM_2SCR  macro !
;

WRAX2NUM_	PROC
		PUSH	BX
		PUSH	DX
		PUSH	DI
		MOV	NUM_[0], ' '
		MOV	NUM_[1], ' '
		MOV	NUM_[2], ' '
		MOV	NUM_[3], ' '
		MOV	NUM_[4], ' '
		MOV	DI, 4
		MOV	BX, 10
LOOP_:		XOR	DX, DX
		DIV	BX
		ADD	DL, '0'
		MOV	NUM_[DI], DL
		DEC	DI
		CMP	AX, 0
		JZ	END_
		JMP	LOOP_
END_:
		POP	DI
		POP	DX
		POP	BX
		RET
		ENDP

;------------------------------------------------------------------------------
;
; Writes(DI)  an addr_mode(BX), and a number(AX)  (as negative, if > A_LE-1000)
;	      ============	 ============
;
;	It needs an    NUM_  DB  '     $'    in the DATA segment
;

DEB_WRNUM_2SCR	PROC
		PUSHAm
		PUSH	BX
		MOV	NUM_[0], ' '
		MOV	NUM_[1], ' '
		MOV	NUM_[2], ' '
		MOV	NUM_[3], ' '
		MOV	NUM_[4], ' '
		CMP	AX, A_LE-1000
		JLE	GO_DEB_WRN_01
		MOV	DX, A_LE
		SUB	DX, AX
		MOV	AX, DX
		MOV	BP, '-'
GO_DEB_WRN_01:
		MOV	SI, 4
		MOV	BX, 10
LOOP_DBWRN_01:	XOR	DX, DX
		DIV	BX
		ADD	DL, '0'
		MOV	NUM_[SI], DL
		DEC	SI
		CMP	AX, 0
		JZ	DEB_WRN_END
		JMP	LOOP_DBWRN_01
DEB_WRN_END:
		CMP	BP, '-'
		JNZ	GO_DEB_WRN_02
		MOV	NUM_[SI], '-'
		DEC	SI
GO_DEB_WRN_02:	POP	BX
		MOVEB	NUM_[SI], AD_MODE_STR[BX]
		MOVE	ES, SCR_SEGM
		MOVEB	ES:[DI], NUM_[0]
		MOVEB	ES:[DI+2], NUM_[1]
		MOVEB	ES:[DI+4], NUM_[2]
		MOVEB	ES:[DI+6], NUM_[3]
		MOVEB	ES:[DI+8], NUM_[4]
		MOVE	ES, MYARENA
		POPAm
		RET
DEB_WRNUM_2SCR	ENDP

;------------------------------------------------------------------------------
;
; Writes a double word to the screen in decimal
;	   =========================
;
;	Uses the  DWNUM_ DB '          $'  in the DATA segment

WRDWNUM_2SCR	MACRO	WHAT_HI, WHAT_LO, WHERE
			PUSH	AX
			PUSH	DX
			MOV	DX, WHAT_HI
			MOV	AX, WHAT_LO
			MOV	DI, WHERE
			CALL	WRDXAX2DWNUM_
			MOVE	ES, SCR_SEGM
			MOVEB	ES:[DI], DWNUM_[0]
			MOVEB	ES:[DI+2], DWNUM_[1]
			MOVEB	ES:[DI+4], DWNUM_[2]
			MOVEB	ES:[DI+6], DWNUM_[3]
			MOVEB	ES:[DI+8], DWNUM_[4]
			MOVEB	ES:[DI+10], DWNUM_[5]
			MOVE	ES, MYARENA
			POP	DX
			POP	AX
		ENDM

;------------------------------------------------------------------------------
;
; Writes the double word number contains DX:AX to the DWNUM_
; ======================
;
;	It needs an    DWNUM_  DB  '          $'    in the DATA segment
;	Call it with the  WRDWNUM_2SCR	macro !
;

WRDXAX2DWNUM_	PROC
		PUSH	BX
		PUSH	DI
		MOV	DWNUM_[0], ' '
		MOV	DWNUM_[1], ' '
		MOV	DWNUM_[2], ' '
		MOV	DWNUM_[3], ' '
		MOV	DWNUM_[4], ' '
		MOV	DWNUM_[5], ' '
		MOV	DI, 5
		MOV	BX, 10
		DIV	BX
		ADD	DL, '0'
		MOV	DWNUM_[DI], DL
		CMP	AX, 0
		JZ	DWEND_
		DEC	DI
DWLOOP_:	XOR	DX, DX
		DIV	BX
		ADD	DL, '0'
		MOV	DWNUM_[DI], DL
		CMP	AX, 0
		JZ	DWEND_
		DEC	DI
		JMP	DWLOOP_
DWEND_:
		POP	DI
		POP	BX
		RET
		ENDP

;------------------------------------------------------------------------------
;
; Writes CX character of a string to the screen(DI)
;	 ========================
;
WRSTR_2SCR	MACRO	STRING, NR_OF_CH, WHERE
			PUSH	BX
			PUSH	CX
			PUSH	DI
			MOV	CX, NR_OF_CH
			MOV	DI, WHERE
			LEA	BX, STRING
			CALL	WRSTR_2SCR_SR
			POP	DI
			POP	CX
			POP	BX
		ENDM

;------------------------------------------------------------------------------
;
; Writes a CX character of a string to the screen(DI)
;	   ========================
;
WRSTR_2SCR_SR	PROC
		MOVE	ES, SCR_SEGM
LOOP_WRSTR_01:	MOVEB	ES:[DI], DS:[BX]
		INC	DI
		INC	DI
		INC	BX
		LOOP	LOOP_WRSTR_01
		MOVE	ES, MYARENA
		RET
WRSTR_2SCR_SR	ENDP


;-----------------------------------------------
;	       Constants		       |
;-----------------------------------------------
NR_OF_OPTIONS	EQU	6	; number of main menu options

OPT_FIRST	EQU	0		;
OPT_SECOND	EQU	1		; options of main menu
OPT_OPTION	EQU	2		;
OPT_START	EQU	3		;
OPT_STOP	EQU	4		;
OPT_EXIT	EQU	5		;

MW_HEAD 	EQU	0	;
AD_MODE 	EQU	2	; parts of the Mars-Word
A_FIELD 	EQU	4	;   in the Arena
B_FIELD 	EQU	6	;     ( displacements )

IMM		EQU	0	;			immediate
DIR		EQU	1	; addressing modes	direct
IND		EQU	2	;(codes in the AD_MODE) indirect
ADI		EQU	3	;			autodecrement indirect

CM_DAT		EQU	0	;
CM_MOV		EQU	1	;
CM_ADD		EQU	2	;
CM_SUB		EQU	3	; commands
CM_JMP		EQU	4	;     ( codes in the MW_HEAD )
CM_JMZ		EQU	5	;
CM_JMN		EQU	6	;
CM_DJN		EQU	7	;
CM_CMP		EQU	8	;
CM_SPL		EQU	9	;
CM_PCT		EQU	10	;


;------------------------------------------------------------------------------
;
; Saves the screen
; ================
;
SAVE_SCREEN_01	PROC	FAR
		PUSHAm
		MOV	CX, SCREEN_01_LE
		XOR	SI, SI
		LEA	DI, SCREEN_01
		MOVE	ES, MYDATA
		MOVE	DS, SCR_SEGM
		CLD
		REP MOVSW
		MOVE	DS, MYDATA
		MOVE	ES, MYARENA
		POPAm
		RET
SAVE_SCREEN_01	ENDP

SAVE_SCREEN_02	PROC	FAR
		PUSHAm
		MOV	CX, SCREEN_02_LE
		XOR	SI, SI
		LEA	DI, SCREEN_02
		MOVE	DS, SCR_SEGM
		MOVE	ES, MYDATA
		CLD
		REP MOVSW
		MOVE	ES, MYARENA
		MOVE	DS, MYDATA
		POPAm
		RET
SAVE_SCREEN_02	ENDP

;------------------------------------------------------------------------------
;
; Loads the screen
; ================
;
LOAD_SCREEN_01	PROC	FAR
		PUSHAm
		XOR	DI, DI
		LEA	SI, SCREEN_01
		MOV	CX, SCREEN_01_LE
		MOVE	ES, SCR_SEGM
		CLD
		REP MOVSW
		MOVE	ES, MYARENA
		POPAm
		RET
LOAD_SCREEN_01	ENDP

LOAD_SCREEN_02	PROC	FAR
		PUSHAm
		XOR	DI, DI
		LEA	SI, SCREEN_02
		MOV	CX, SCREEN_02_LE
		MOVE	ES, SCR_SEGM
		CLD
		REP MOVSW
		MOVE	ES, MYARENA
		POPAm
		RET
LOAD_SCREEN_02	ENDP


;---------------------------------------
;	   Subroutines		       |
;---------------------------------------
;------------------------------------------------------------------------------
;
; Clear screen
; ============
;
;	It smashes : DI CX
;
CLS		PROC	FAR
		XOR	DI, DI
		MOV	CX, 80*(25-4)
		MOVE	ES, SCR_SEGM
LOOP_CLS:	MOV	byte ptr ES:[DI+640], ' '
		INC	DI
		INC	DI
		LOOP	LOOP_CLS
		MOVE	ES, MYARENA
		RET
CLS		ENDP

;------------------------------------------------------------------------------
;
; Opens a menu-window at WX,WY	with WL lenght, and WW width, and TABLE text
; ===================
;
WOPEN		MACRO	WHICH_MENU
			PUSHAm
			LEA	DI, WHICH_MENU
			CALL	WOPEN_SR
			POPAm
		ENDM

;------------------------------------------------------------------------------
;
; Opens a menu-window at WX,WY	with WL lenght, and WW width
; ===================
;
WOPEN_SR	PROC
		MOV	BX, [DI]	; Y-pos
		MOV	AX, [DI+2]	; X_pos
		MOV	BP, [DI+4]	; widht
		MOV	DX, [DI+6]	; lenght
		MOV	SI, [DI+10]	; begin of table

		MOV	DI, BX
		SHL	DI, 1
		shl    di,1
		shl    di,1
		ADD	DI, BX
		ADD	DI, BX
		SHL	DI, 1
		shl    di,1
		shl    di,1
		shl    di,1
		ADD	DI, AX
		ADD	DI, AX
		MOV	CX, BP
		MOVE	ES, SCR_SEGM
LOOP_WOP_01:	PUSH	CX
		MOV	CX, DX
LOOP_WOP_03:
		MOVEB	ES:[DI], [SI]
		INC	SI
		MOV	byte ptr ES:[DI+1], 00000111b
		ADD	DI, 2
		LOOP	LOOP_WOP_03
		POP	CX
		ADD	DI, 160
		SUB	DI, DX
		SUB	DI, DX
		LOOP	LOOP_WOP_01
		MOVE	ES, MYARENA

WOPEN_SR_EXIT:	RET
WOPEN_SR	ENDP

;------------------------------------------------------------------------------
;
; Light the DI-th option of the main menu
; =======================================
;
LIGHT_MM	PROC	FAR
		PUSHAm
		MOV	SI, DI	;  DI <- 18*DI
		SHL	DI, 1	;
		shl    di,1
		shl    di,1
		ADD	DI, SI	;
		SHL	DI, 1	;
		ADD	DI, MENU_BEGIN+1
		MOV	CX, 8
		MOVE	ES, SCR_SEGM
LOOP_MENU_01:	mov	byte ptr ES:[DI], 01110000b
		mov	byte ptr ES:[DI+160], 01110000b
		INC	DI
		INC	DI
		LOOP	LOOP_MENU_01
		MOVE	ES, MYARENA
		POPAm
		RET
LIGHT_MM	ENDP


;------------------------------------------------------------------------------
;
; Unlight the DI-th option of the main menu
; =========================================
;
UNLIGHT_MM	PROC	FAR
		PUSHAm
		MOV	SI, DI
		SHL	DI, 1
		shl    di,1
		shl    di,1
		ADD	DI, SI
		SHL	DI, 1
		ADD	DI, MENU_BEGIN+1
		MOV	CX, 8
		MOVE	ES, SCR_SEGM
LOOP_MENU_02:	mov	byte ptr ES:[DI], 00000111B
		mov	byte ptr ES:[DI+160], 00000111B
		INC	DI
		INC	DI
		LOOP	LOOP_MENU_02
		MOVE	ES, MYARENA
		POPAm
		RET
UNLIGHT_MM	ENDP

;------------------------------------------------------------------------------
;
; Handle a window
; ===============
;
HANDLE_W	MACRO	WHICH_WINDOW
			PUSHAm
			LEA	SI, WHICH_WINDOW
			CALL	HANDLE_W_SR
			POPAm
		ENDM

;------------------------------------------------------------------------------
;
; Handle a window
; ===============
;

HANDLE_W_SR	PROC
		PUSHAm

HWSR_START:
		MOV	WINDOW_MOVED, NO
LOOP_HWSR_01:
		KEYBRD	KBD_GETSHIFTST
		AND	AL, 00010000B	; SCROLL LOCK
		CMP	AL, 00010000B
		JZ	HW_MOVE_WINDOW
		KEYBRD	KBD_LDABUTTON
		JZ	LOOP_HWSR_01
		MOV	KEYCODE, AX
		JMP	GO_HWSR_EXIT
HW_MOVE_WINDOW:
		KEYBRD	KBD_GETSHIFTST
		AND	AL, 00010000B	; SCROLL LOCK
		CMP	AL, 00010000B
		JNZ	LOOP_HWSR_01
		KEYBRD	KBD_LDABUTTON
		JZ	HW_MOVE_WINDOW
		MOV	WINDOW_MOVED, YES
		KEYBRD	KBD_GETABUTTON

		CMP	AH, 50H       ; DOWN
		JNZ	GO_HW_01
		INC	word ptr [SI]
		MOV	CX, [SI+8]
		ADD	SI, 12
LOOP_HW_05:	INC	byte ptr [SI]
		INC	SI
		LOOP	LOOP_HW_05
		JMP	GO_HWSR_EXIT
GO_HW_01:
		CMP	AH, 48H       ; UP
		JNZ	GO_HW_02
		COMPB	[SI], 4
		JE	GO_SCRUP_01
		DEC	word ptr [SI]
		MOV	CX, [SI+8]
		ADD	SI, 12
LOOP_HW_06:	DEC	byte ptr [SI]
		INC	SI
		LOOP	LOOP_HW_06
GO_SCRUP_01:	JMP	GO_HWSR_EXIT
GO_HW_02:
		CMP	AH, 4DH       ; RIGHT
		JNZ	GO_HW_03
		INC	word ptr [SI+2]
		MOV	CX, [SI+8]
		ADD	SI, 12
		ADD	SI, CX
LOOP_HW_07:	INC	byte ptr [SI]
		INC	SI
		LOOP	LOOP_HW_07
		JMP	GO_HWSR_EXIT
GO_HW_03:
		CMP	AH, 4BH       ; LEFT
		JNZ	GO_HW_04
		COMPB	[SI+2], 0
		JE	GO_SCRLE_01
		DEC	word ptr [SI+2]
		MOV	CX, [SI+8]
		ADD	SI, 12
		ADD	SI, CX
LOOP_HW_08:	DEC	byte ptr [SI]
		INC	SI
		LOOP	LOOP_HW_08
GO_SCRLE_01:	JMP	GO_HWSR_EXIT
GO_HW_04:
		CMP	AH, 91H       ; CTRL-DOWN
		JNZ	GO_HW_05
		INC	word ptr [SI+4]
		JMP	GO_HWSR_EXIT
GO_HW_05:
		CMP	AH, 8DH       ; CTRL-UP
		JNZ	GO_HW_06
		CMP	word ptr [SI+4], 3
		JZ	GO_CTRL_UP_01
		DEC	word ptr [SI+4]
GO_CTRL_UP_01:	JMP	GO_HWSR_EXIT
GO_HW_06:
		CMP	AH, 74H       ; CTRL-RIGHT
		JNZ	GO_HW_07
		INC	word ptr [SI+6]
		JMP	GO_HWSR_EXIT
GO_HW_07:
		CMP	AH, 73H       ; CTRL-LEFT
		JNZ	GO_HW_08
		CMP	word ptr [SI+6], 3
		JZ	GO_CTRL_LE_01
		DEC	word ptr [SI+6]
GO_CTRL_LE_01:	JMP	GO_HWSR_EXIT
GO_HW_08:
		JMP	LOOP_HWSR_01

GO_HWSR_EXIT:	POPAm
		RET
HANDLE_W_SR	ENDP


;------------------------------------------------------------------------------
;
; Handle a submenu
; ================
;
HANDLE_SM	MACRO	WHICH_MENU
			PUSHAm
			LEA	SI, WHICH_MENU
			CALL	HANDLE_SM_SR
			POPAm
		ENDM

;------------------------------------------------------------------------------
;
; Handle a submenu
; ================
;
LIGHT_SM	PROC
		PUSHAm
		ADD	BX, DI
		MOV	CX, BP
		MOV	SI, BX
		SHL	SI, 1
		shl    si,1
		shl    si,1
		ADD	SI, BX
		ADD	SI, BX
		SHL	SI, 1
		shl    si,1
		shl    si,1
		shl    si,1
		ADD	SI, AX
		ADD	SI, AX
		INC	SI
		MOVE	ES, SCR_SEGM
LOOP_LSM_01:	mov	byte ptr ES:[SI], 01110000b
		INC	SI
		INC	SI
		LOOP	LOOP_LSM_01
		MOVE	ES, MYARENA
		POPAm
		RET
LIGHT_SM	ENDP

UNLIGHT_SM	PROC
		PUSHAm
		ADD	BX, DI
		MOV	CX, BP
		MOV	SI, BX
		SHL	SI, 1
		shl    si,1
		shl    si,1
		ADD	SI, BX
		ADD	SI, BX
		SHL	SI, 1
		shl    si,1
		shl    si,1
		shl    si,1
		ADD	SI, AX
		ADD	SI, AX
		INC	SI
		MOVE	ES, SCR_SEGM
LOOP_ULSM_01:	mov	byte ptr ES:[SI], 00000111b
		INC	SI
		INC	SI
		LOOP	LOOP_ULSM_01
		MOVE	ES, MYARENA
		POPAm
		RET
UNLIGHT_SM	ENDP


HANDLE_SM_SR	PROC
HSMSR_START:
		MOV	DI, [SI-2]	; SUBM_PTR
		MOV	BX, [SI]
		MOV	AX, [SI+2]
		INC	AX
		MOV	DX, [SI+4]
		DEC	DX
		MOV	BP, [SI+6]
		SUB	BP, 2
		CALL	LIGHT_SM
		CALL	HANDLE_W_SR
		PUSHAm
LOOP_HSMSR_01:
GO_HSMSR_30:
		MOV	AX, KEYCODE
		CMP	WINDOW_MOVED, YES
		JNZ	GO_HSMSR_301
		JMP	GO_HSMSR_06
GO_HSMSR_301:
		KEYBRD	KBD_GETABUTTON
		CMP	AX, 011BH	; KEY_ESC
		JNZ	GO_HSMSR_01
		POPAm
		MOV	[SI-2], DI
		CALL	UNLIGHT_SM
		STC
		JMP	GO_HSMSR_EXIT
GO_HSMSR_01:
		CMP	AH, 50H       ; KEY_DOWN
		JNZ	GO_HSMSR_02
		POPAm
		CALL	UNLIGHT_SM
		INC	DI
		CMP	DI, DX
		JL	GO_HSKD_01
		MOV	DI, 1
GO_HSKD_01:	MOV	[SI-2], DI
		JMP	HSMSR_START
GO_HSMSR_02:
		CMP	AH, 48H       ; KEY_UP
		JNZ	GO_HSMSR_03
		POPAm
		CALL	UNLIGHT_SM
		DEC	DI
		CMP	DI, 0
		JG	GO_HSKU_01
		MOV	DI, DX
		DEC	DI
GO_HSKU_01:	MOV	[SI-2], DI
		JMP	HSMSR_START
GO_HSMSR_03:
		CMP	AX, 1C0DH	; KEY_ENTER
		JNZ	GO_ENT_01
		MOV	CS:ENTER_PRESS, YES
		JMP	GO_HSMSR_06
GO_ENT_01:	POPAm
		JMP	HSMSR_START
GO_HSMSR_06:
		POPAm
		MOV	DI, [SI-2]
		CALL	UNLIGHT_SM
		CLC
GO_HSMSR_EXIT:	RET
HANDLE_SM_SR	ENDP

;------------------------------------------------------------------------------
;
; Initalize the cursors of textprocessor (only the current players textp)
; =====================
;
TEXTP_INIT	PROC
		MOV	BX, CURR_PL
		MOV	PROG_PTR_[BX], 0
		MOV	PROG_PTR2_[BX], 0
		MOV	PROG_WBE_[BX], 0
		MOV	PROG_WBE2_[BX], 0
		MOV	PROG_WEN_[BX], 0
		RET
TEXTP_INIT	ENDP


;---------------
;    REDCODE   |
;---------------
;------------------------------------------------------------------------------
;
; Writes a message in a window, and waits a button
; ================
;
MESSAGE 	MACRO	ERROR_MESSAGE
			LEA	DX, ERROR_MESSAGE
			CALL	WAIT_A_MINUTE
		ENDM

WAIT_A_MINUTE	PROC
W_A_M_START:
		WOPEN	MESS_WIND
		CUR_POS MESS_POS[0], MESS_POS[1]
		DOSCALL DOS_STWRSTR
		HANDLE_W  MESS_WIND
		CALL	LOAD_SCREEN_02
		CMP	WINDOW_MOVED, YES
		JZ	W_A_M_START
		KEYBRD	KBD_GETABUTTON
		RET
WAIT_A_MINUTE	ENDP

;------------------------------------------------------------------------------
;
; Program buffer to screen, (only by program tests used)
;	  ================
;
;	It smashes : AX BX CX DX

WR_BUFF 	PROC
		MOV	CX, PROG_BUFF[2]
		XOR	BX, BX
LOOP_WR_BUFF:	MOV	DL, PROG[BX]
		DOSCALL DOS_STWRCH
		INC	BX
		CMP	BX, CX
		JL	LOOP_WR_BUFF
		RET
WR_BUFF 	ENDP

;------------------------------------------------------------------------------
;
; Set BX to the next line in the buffer
;		=========
;
;	Returns with ZF, if it's END OF FILE
;
;	It smashes : BX

NEXT_LINE	PROC
LOOP_NEXT_LINE: CMP	PROG[BX], EOF
		JZ	NEXT_LINE_EXIT
		CMP	PROG[BX], CR
		JZ	GO_NEXT_LINE
		INC	BX
		JMP	LOOP_NEXT_LINE
GO_NEXT_LINE:	INC	BX
		CMP	PROG[BX], EOF
NEXT_LINE_EXIT: RET
NEXT_LINE	ENDP

;------------------------------------------------------------------------------
;
; Set BX to the previous line in the buffer
;		=============
;
;	Returns with ZF, if it's TOP OF FILE
;
;	It smashes : BX

PREV_LINE	PROC
		CMP	BX, 0
		JZ	PREV_LINE_EXIT
		CMP	PROG[BX-1], CR
		JNZ	LOOP_PREV_LINE
		DEC	BX
		CMP	BX, 0
		JZ	PREV_LINE_EXIT
LOOP_PREV_LINE: DEC	BX
		CMP	BX, 0
		JZ	PREV_LINE_EXIT
		CMP	PROG[BX], CR
		JNZ	LOOP_PREV_LINE
		INC	BX
		CMP	BX, 0
PREV_LINE_EXIT: RET
PREV_LINE	ENDP

;------------------------------------------------------------------------------
;
; Clears the buffer to the end of this line  ( not is use )
; ======	    ==========

CLR_LINE	PROC
		PUSH	AX
		PUSH	CX
		PUSH	DX
		PUSH	DI
		PUSH	SI
		MOV	DX, BX
		MOV	DI, BX
		CALL	NEXT_LINE

		MOV	CX, PROG_BUFF[2]
		SUB	CX, BX
		CMP	CX, 0
		JNZ	GO_CLR_LINE_01
		MESSAGE HIGHER_VERS_STR
		JMP	CLR_LINE_EXIT
GO_CLR_LINE_01: MOV	SI, BX
		SUB	SI, DX
		MOV	BX, DX
LOOP_CLR_LINE:	MOV	AL, PROG[BX+SI]
		MOV	PROG[BX], AL
		INC	BX
		LOOP	LOOP_CLR_LINE
		SUB	PROG_BUFF[2], SI
		MOV	BX, DX
CLR_LINE_EXIT:	POP	SI
		POP	DI
		POP	DX
		POP	CX
		POP	AX
		RET
CLR_LINE	ENDP

;------------------------------------------------------------------------------
;
; Returns with ZF, if it's a digit    ( PROG[BX] )
;			     =====
DIGIT		PROC
		PUSH	DX
		MOV	DL, PROG[BX]
		CMP	DL, '0'
		JL	DIGIT_EXIT
		CMP	DL, '9'
		JG	DIGIT_EXIT
		CMP	DL, PROG[BX]
DIGIT_EXIT:	POP	DX
		RET
DIGIT		ENDP

;------------------------------------------------------------------------------
;
; Returns with ZF, if it's a space or a tab
;			     =====	===
SPACE_OR_TAB	PROC
		PUSH	DX
		MOV	DL, PROG[BX]
		CMP	DL, SPACE
		JZ	S_OR_T_EXIT
		CMP	DL, TAB
S_OR_T_EXIT:	POP	DX
		RET
SPACE_OR_TAB	ENDP

;------------------------------------------------------------------------------
;
; Sets BX to the next letter
;		 ===========
;
;	It smashes : BX
;
NEXT_CHAR	PROC
LOOP_NEXT_CHAR: CALL	SPACE_OR_TAB
		JNZ	NEXT_CHAR_EXIT
		INC	BX
		CMP	BX, PROG_BUFF[2]
		JGE	NEXT_CHAR_EXIT
		JMP	LOOP_NEXT_CHAR
NEXT_CHAR_EXIT: RET
NEXT_CHAR	ENDP

;------------------------------------------------------------------------------
;
; Sets BX to the next space or tab
;		 =================
;
;	It smashes : BX
;
NEXT_SPACE	PROC
LOOP_NXT_SPACE: CALL	SPACE_OR_TAB
		JZ	NEXT_SP_EXIT
		INC	BX
		CMP	BX, PROG_BUFF[2]
		JGE	NEXT_SP_EXIT
		JMP	LOOP_NXT_SPACE
NEXT_SP_EXIT:	RET
NEXT_SPACE	ENDP

;------------------------------------------------------------------------------
;
; Writes labels to the screen	( only by tests used )
;	 ====================
;
;	It smashes : AX BX CX DX DI SI
;
WR_LABELS	PROC
		XOR	BX, BX
		DEC	BX

LOOP_WR_LS_01:	INC	BX
		CMP	BX, LABEL_DB
		JZ	WR_LABELS_EXIT
		MOV	CL, LABEL_LENGHT[BX]
		XOR	CH, CH
		MOV	SI, BX
		SHL	SI, 1
		SHL	SI, 1
		SHL	SI, 1
		SHL	SI, 1
		XOR	DI, DI
		DEC	DI

LOOP_WR_LS_02:	INC	DI
		CMP	DI, CX
		JZ	GO51
		MOV	DL, LABELS[SI]
		DOSCALL DOS_STWRCH
		INC	SI
		JMP	LOOP_WR_LS_02

GO51:		MOV	DL, LABEL_VALUE[BX]
		ADD	DL, '0'
		DOSCALL DOS_STWRCH
		JMP	LOOP_WR_LS_01

WR_LABELS_EXIT: RET
WR_LABELS	ENDP

;------------------------------------------------------------------------------
;
; Compares CX char at [DI] and [SI],   and ZF, if equal
; ========
;
;	It smashes : CX DI SI
;
S_COMP		PROC
		PUSH	CX
		DEC	CX		; words, not bytes
LOOP_S_COMP:	COMP	[SI], [DI]
		JNZ	S_COMP_EXIT
		INC	SI
		INC	DI
		LOOP	LOOP_S_COMP
		SUB	CX, CX		; set ZF
S_COMP_EXIT:	POP	CX
		RET
S_COMP		ENDP

;------------------------------------------------------------------------------
;
; Loads a number to AX from PROG,   and ZF, if it's a legal number
;	  ============
;
;	It smashes : AX
;
LD_NM_2AX	PROC
		PUSH	BX
		PUSH	CX
		PUSH	DX
		CALL	DIGIT
		JNZ	LD_NM_2AX_EXIT
		XOR	AX, AX
LOOP_NM_2AX:	MOV	DL, PROG[BX]
		XOR	DH, DH
		SUB	DX, '0'
		MOV	CX, AX		;
		SHL	AX, 1		; AX <- 10*AX
		shl    ax,1
		shl    ax,1
		ADD	AX, CX		;
		ADD	AX, CX		;
		ADD	AX, DX
		INC	BX
		CALL	DIGIT
		JZ	LOOP_NM_2AX
		CALL	SPACE_OR_TAB
		JZ	LD_NM_2AX_EXIT
		CMP	PROG[BX], CR
LD_NM_2AX_EXIT: POP	DX
		POP	CX
		POP	BX
		RET
LD_NM_2AX	ENDP

;------------------------------------------------------------------------------
;
; Loads a double word to DX:AX from PROG,   and ZF, if it's a legal number
;	  ====================
;
;	It smashes : DX, AX
;
LD_DWNM_2DXAX	PROC
		PUSH	BX
		PUSH	CX
		PUSH	DI
		PUSH	SI
		PUSH	BP
		XOR	BP, BP
		XOR	DX, DX
LOOP_DWNM_01:	MOV	CL, PROG[BX]
		XOR	CH, CH
		SUB	CX, '0'
		MOVDW	SI, DI, DX, BP	;
		SHL	BP, 1		;
		RCL	DX, 1		;
		SHL	BP, 1		;
		RCL	DX, 1		;
		SHL	BP, 1		;
		RCL	DX, 1		;
		ADDDW	DX, BP, SI, DI	;
		ADDDW	DX, BP, SI, DI	;
		ADDDW	DX, BP, 0, CX
		INC	BX
		CALL	DIGIT
		JZ	LOOP_DWNM_01
		CALL	SPACE_OR_TAB
		JZ	DWNM_EXIT
		CMP	PROG[BX], CR
DWNM_EXIT:	MOV	AX, BP
		POP	BP
		POP	SI
		POP	DI
		POP	CX
		POP	BX
		RET
LD_DWNM_2DXAX	ENDP

;------------------------------------------------------------------------------
;
; Loads the relative address that this label means to AX
;				       =====	   =====
;
;	It smashes : AX
;
LABVALUE_2AX	PROC
		PUSH	BX
		PUSH	CX
		PUSH	DX
		PUSH	DI
		PUSH	SI

		MOV	DX, BX
		XOR	BX, BX
		DEC	BX
LOOP_LABVAL:	INC	BX		;
		CMP	BX, LABEL_DB	; LOOP OF LABELS
		JZ	ISNT_SUCH_L
		MOV	AX, BX
		SHL	AX, 1
		shl    ax,1
		shl    ax,1
		shl    ax,1
		MOV	SI, OFFSET PROG
		ADD	SI, DX
		MOV	DI, OFFSET LABELS
		ADD	DI, AX
		MOV	CL, LABEL_LENGHT[BX]
		XOR	CH, CH
		CALL	S_COMP
		JNZ	LOOP_LABVAL

		MOV	AL, LABEL_VALUE[BX]	; MEGVAN A LABEL
		XOR	AH, AH
		MOV	DX, LINE_COUNTER  ; SOR
		SUB	AX, DX
		JGE	L_V_2AX_EXIT
		NEG	AX
		MOV	NEGATIVE, 1
		JMP	L_V_2AX_EXIT

ISNT_SUCH_L:	STC
		JMP	L_V_2AX_ERROR

L_V_2AX_EXIT:	CLC
L_V_2AX_ERROR:	POP	SI
		POP	DI
		POP	DX
		POP	CX
		POP	BX
		RET
LABVALUE_2AX	ENDP

;------------------------------------------------------------------------------
;
; Copies PROG to PROGTEXT and doesn't inserts the LFs   ( AFTER TEXTP )
; =======================
;
PROG_2_PROGTEXT PROC
		PUSHAm
		MOV	BX, CURR_PL
		MOVE	PROGTEXT_LE[BX], PROG_BUFF[2]
		MOV	DI, PROGTEXT_PTR[BX]
		XOR	SI, SI
LOOP_PP_01:	MOVEB	PROGTEXT[DI], PROG[SI]
		INC	DI
		INC	SI
		CMP	PROG[SI-1], EOF
		JZ	PP_01_EXIT
		JMP	LOOP_PP_01
PP_01_EXIT:	POPAm
		RET
PROG_2_PROGTEXT ENDP

;------------------------------------------------------------------------------
;
; Copies PROGTEXT to PROG and doesn't deletes the LFs  (BEFORE REDCD & TEXTP)
; =======================
;
PROGTEXT_2_PROG PROC
		PUSHAm
		MOV	BX, CURR_PL
		MOVE	PROG_BUFF[2], PROGTEXT_LE[BX]
		MOV	SI, PROGTEXT_PTR[BX]
		XOR	DI, DI
LOOP_PP_50:	MOVEB	PROG[DI], PROGTEXT[SI]
		INC	DI
		INC	SI
		CMP	PROGTEXT[SI-1], EOF
		JZ	PP_50_EXIT
		JMP	LOOP_PP_50
PP_50_EXIT:	POPAm
		RET
PROGTEXT_2_PROG ENDP

;------------------------------------------------------------------------------
;
; Copies PROGTEXT to PROG and inserts the LFs	( BEFORE SAVE )
; =======================
;
INS_LFs_2_PR	PROC
		PUSHAm
		MOV	BX, CURR_PL
		MOVE	PROG_BUFF[2], 0
		MOV	SI, PROGTEXT_PTR[BX]
		XOR	DI, DI
LOOP_PP_51:	MOVEB	PROG[DI], PROGTEXT[SI]
		INC	PROG_BUFF[2]
		CMP	PROGTEXT[SI], CR
		JNZ	GO_PP_51
		INC	DI
		MOV	PROG[DI], LF
		INC	PROG_BUFF[2]
GO_PP_51:	INC	DI
		INC	SI
		CMP	PROGTEXT[SI], EOF
		JZ	PP_51_EXIT
		CMP	DI, NR_OF_CHARS[BX]
		JGE	PP_51_EXIT
		JMP	LOOP_PP_51
PP_51_EXIT:	MOV	PROG[DI], EOF
		INC	PROG_BUFF[2]
		POPAm
		RET
INS_LFs_2_PR	ENDP

;------------------------------------------------------------------------------
;
; Copies PROG to PROGTEXT and deletes the LFs	  ( AFTER LOAD )
; =======================
;
DEL_LFs_2_PT	PROC
		PUSHAm
		MOV	BX, CURR_PL
		MOV	PROGTEXT_LE[BX], 0	; w/  LFs
		MOVE	NR_OF_CHARS[BX], 0	; w/o LFs
		MOV	DI, PROGTEXT_PTR[BX]
		XOR	SI, SI
LOOP_PP_58:	MOVEB	PROGTEXT[DI], PROG[SI]
		INC	PROGTEXT_LE[BX]
		CMP	PROG[SI], CR		; if CR, then
		JNZ	GO_PP_58
		INC	SI			; skip LF
		INC	NR_OF_CHARS[BX] 	;
GO_PP_58:	INC	DI		;
		INC	SI		; next char
		INC	NR_OF_CHARS[BX] ;
		CMP	PROG[SI], EOF
		JZ	PP_58_EXIT
		CMP	SI, PROG_BUFF[2]
		JGE	PP_58_EXIT
		JMP	LOOP_PP_58
PP_58_EXIT:	MOV	PROGTEXT[DI], EOF
		INC	PROGTEXT_LE[BX]
		POPAm
		RET
DEL_LFs_2_PT	ENDP

;---------------
;     MARS     |
;---------------
;------------------------------------------------------------------------------
;
; Signs the DI mars-word, and counts the banners of battle-programs
; ===== 		  ==========
;
;	It smashes: AX

SIGNS_DI_MW	PROC	FAR
		CMP	GRAPHIC_DISPLAY, YES
		JNZ	GO_SIGNS_CHAR
		CALL	SIGNS_GRAPH
		JMP	SIGNS_GR_EXIT
GO_SIGNS_CHAR:	PUSH	BX
		PUSH	DX
		PUSH	DI
		MOV	BX, CURR_PL
		SHR	BL, 1
		INC	BL
		MOV	BH, ARENA_B[DI+MW_HEAD]
		MOV	ARENA_B[DI+MW_HEAD], BL
		XOR	DX, DX			; DI <- DI/20
		MOV	AX, DI			;
		MOV	DI, 20			; 0..3200 <- 0..64000
		DIV	DI			;
		AND	AX, 1111111111111110B	;
		MOV	DI, AX			;
		MOVE	ES, SCR_SEGM
		MOV	ES:[DI+640], BL
		MOVE	ES, MYARENA
		MOV	DI, CURR_PL
		CMP	BH, BL
		JZ	SIGNS_DI_EXIT
		CMP	BH, 0
		JZ	GO_SIGNS_02
		MOV	BX, 2
		SUB	BX, DI
		DEC	PR_OWN[BX]
GO_SIGNS_02:	INC	PR_OWN[DI]
SIGNS_DI_EXIT:
		POP	DI
		POP	DX
		POP	BX
SIGNS_GR_EXIT:	RET
SIGNS_DI_MW	ENDP


;------------------------------------------------------------------------------
;
; Rereads ARENA, if somebody have toggled the DISPLAY MODE
; =============
;
REREAD_ARENA	PROC
		PUSHAm
		CMP	GRAPHIC_DISPLAY, YES
		JZ	GRAPH_DISP
		JMP	CHAR_DISP
GRAPH_DISP:	CMP	OLD_DISP_GRAPH, YES
		JNZ	READ_2_GRAPH
		JMP	REREAD_A_EXIT
READ_2_GRAPH:
		MOV	OLD_DISP_GRAPH, YES
		XOR	BX, BX
		MOV	CX, A_LE
LOOP_R2G:	CMP	ARENA_B[BX+MW_HEAD], 0
		JMP	REREAD_A_EXIT

CHAR_DISP:	CMP	OLD_DISP_GRAPH, YES
		JZ	READ_2_CHAR
		JMP	REREAD_A_EXIT
READ_2_CHAR:
		MOV	OLD_DISP_GRAPH, NO
		XOR	BX, BX
		MOV	CX, A_LE
LOOP_R2C:
		XOR	DX, DX			; DI <- BX/20
		MOV	AX, BX			;
		MOV	DI, 20			; 0..3200 <- 0..64000
		DIV	DI			;
		AND	AX, 1111111111111110B	;
		MOV	DI, AX			;
		MOV	DL, ARENA_B[BX+MW_HEAD]
		MOVE	ES, SCR_SEGM
		MOV	byte ptr ES:[DI+640], DL
		MOVE	ES, MYARENA
		ADD	BX, 8
		LOOP	LOOP_R2C

REREAD_A_EXIT:	POPAm
		RET
REREAD_ARENA	ENDP


