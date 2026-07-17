

;---------------
;     MARS     |
;---------------
;-----------------------------------------------
;	     Arena initalization	       |
;-----------------------------------------------
MARS_INIT	PROC
		pusham

		MOV	CX, A_LE*4		;
		XOR	BX, BX			; clear ARENA
LOOP_MARS_03:	MOV	ARENA[BX], 0		;
		INC	BX			;
		INC	BX			;
		LOOP	LOOP_MARS_03		;

		XOR	BX, BX			;
LOOP_CLS_GRAPH: MOV	GRAPH_SCREEN[BX], 0	; clear GRAPH_SCREEN
		ADD	BX, 2			;
		CMP	BX, 08000H		;
		JB	LOOP_CLS_GRAPH		;

		MOV	ARENA_PTR1, 0		; first program place
		MOV	ARENA_PTR2, A_LE/2	; 2nd program place, if facing
		CMP	RANDOM_POS, YES
		JNZ	GO_MARS_374
		MOV	ARENA_PTR2, 1500	;
		DOSCALL DOS_GETTIME		; 2nd program place, if random
		MOV	AL, DL			;
		XOR	AH, AH			;
		SHR	AX, 1			;
		MOV	CL, DL			;
		XOR	CH, CH			;
LOOP_RANDOM_01: ADD	ARENA_PTR2, AX		;
		LOOP	LOOP_RANDOM_01		;

GO_MARS_374:	MOV	DI, ARENA_PTR1	; ARENA_PTR   ;
		SHL	DI, 1			      ;
		shl    di,1
		shl    di,1
		MOV	SI, 0		; CODE_PTR    ; first program
		MOV	CX, CODE_BUFF_MAX*4	      ;
LOOP_MARS_01:	MOVE	ARENA[DI], CODE_BUFF[SI]      ;   to ARENA
		INC	DI			      ;
		INC	DI			      ;     from CODE
		INC	SI			      ;
		INC	SI			      ;
		LOOP	LOOP_MARS_01		      ;

		MOV	DI, ARENA_PTR2		      ;
		SHL	DI, 1			      ;
		shl    di,1
		shl    di,1
		MOV	SI, CODE_BUFF_MAX*8	      ; 2nd program
		MOV	CX, CODE_BUFF_MAX*4	      ;
LOOP_MARS_02:	MOVE	ARENA[DI], CODE_BUFF[SI]      ;   to ARENA
		INC	DI			      ;
		INC	DI			      ;     from CODE
		INC	SI			      ;
		INC	SI			      ;
		LOOP	LOOP_MARS_02		      ;

		MOVDW	STEPS_COUNT_HI, STEPS_COUNT_LO, NR_OF_STEPS_HI, NR_OF_STEPS_LO

		MOV	Q_LE[0], 2		; queues of programs
		MOV	Q_LE[2], 2		;
		MOV	Q_BEGIN[0], 0		;
		MOVE	Q_BEGIN[2], Q_LE_MAX	;
		MOV	Q_PTR[0], 0		;
		MOVE	Q_PTR[2], Q_LE_MAX	;

		MOVE	PR_OWN[0], PR_OWN_BASE[0]     ; flags of programs
		MOVE	PR_OWN[2], PR_OWN_BASE[2]     ;
		MOV	OLD_DISP_GRAPH, YES  ; so as to reread ARENA first

		MOV	AX, STARTS[0]		;
		ADD	AX, ARENA_PTR1		; starts of programs
		MOV	QUEUE[0], AX		;
		MOV	DI, Q_LE_MAX		;
		MOV	AX, STARTS[2]		;
		ADD	AX, ARENA_PTR2		;
		MOV	QUEUE[DI], AX		;

		MOV	WIN_STR_OUT_YET, NO
		MOV	CURR_PL, 0
		MOVE	A_D_S_PR1, QUEUE[0]
		MOV	DI, Q_LE_MAX
		MOVE	A_D_S_PR2, QUEUE[DI]
		MOV	BATTLE_P_ALIVE[0], YES
		MOV	BATTLE_P_ALIVE[2], YES
		MOV	BOTH_DIED, NO
		MOVE	MYPC, QUEUE[0]
		MOVE	A_MYPC, MYPC
		SHL	A_MYPC, 1
		SHL	A_MYPC, 1
		SHL	A_MYPC, 1

		popam
		RET
MARS_INIT	ENDP


;-----------------------------------------------
;      The real Memory Array Redcode System    |
;-----------------------------------------------
MARS		PROC
		pusham

;-----------------------------------------------
;	     1. Instruction fetch	       |
;-----------------------------------------------
		MOV	BX, CURR_PL
		MOV	DI, A_MYPC
		MOVE	INSTR_REG[MW_HEAD], ARENA[DI+MW_HEAD]
		MOVE	INSTR_REG[AD_MODE], ARENA[DI+AD_MODE]
		MOVE	INSTR_REG[A_FIELD], ARENA[DI+A_FIELD]
		MOVE	INSTR_REG[B_FIELD], ARENA[DI+B_FIELD]
		MOV	AX, INSTR_REG[MW_HEAD]
		MOV	CM_CODE, AH
		XOR	AH, AH
		MOV	MW_OWNER, AX
		MOV	AX, INSTR_REG[AD_MODE]
		MOV	A_AD_MODE, AH
		MOV	B_AD_MODE, AL

;-----------------------------------------------
;	     2. Effective op. evaluation       |
;-----------------------------------------------
AEOLOC: 	MOVE	A_EO_LOC, MYPC
		CMP	A_AD_MODE, DIR	   ;=1
		JL	AEOLOC_READY
		MOV	DI, MYPC
		ADD	DI, INSTR_REG[A_FIELD]
		ROLL	DI, A_LE
		MOV	A_EO_LOC, DI
		CMP	A_AD_MODE, IND	   ;=2
		JL	AEOLOC_READY
		MOV	SI, DI
		SHL	SI, 1
		shl    si,1
		shl    si,1
		ADD	DI, ARENA[SI+B_FIELD]
		ROLL	DI, A_LE
		MOV	A_EO_LOC, DI
		CMP	A_AD_MODE, ADI	   ;=3
		JL	AEOLOC_READY
		ADD	A_EO_LOC, A_LE-1
		ROLL	A_EO_LOC, A_LE

AEOLOC_READY:	MOV	DI, A_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		MOVE	A_EO_FIELD, ARENA[DI+A_FIELD]

BEOLOC: 	MOVE	B_EO_LOC, MYPC
		CMP	B_AD_MODE, DIR	   ;=1
		JL	BEOLOC_READY
		MOV	DI, MYPC
		ADD	DI, INSTR_REG[B_FIELD]
		ROLL	DI, A_LE
		MOV	B_EO_LOC, DI
		CMP	B_AD_MODE, IND	   ;=2
		JL	BEOLOC_READY
		MOV	SI, DI
		SHL	SI, 1
		shl    si,1
		shl    si,1
		ADD	DI, ARENA[SI+B_FIELD]
		ROLL	DI, A_LE
		MOV	B_EO_LOC, DI
		CMP	B_AD_MODE, ADI	   ;=3
		JL	BEOLOC_READY
		ADD	B_EO_LOC, A_LE-1
		ROLL	B_EO_LOC, A_LE

BEOLOC_READY:	MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		MOVE	B_EO_FIELD, ARENA[DI+B_FIELD]

;-----------------------------------------------
;	     3. Auto decrement		       |
;-----------------------------------------------
		CMP	A_AD_MODE, ADI
		JNZ	GO01
		MOV	DI, INSTR_REG[A_FIELD]
		ADD	DI, MYPC
		ROLL	DI, A_LE
		SHL	DI, 1
		shl    di,1
		shl    di,1
		ADD	ARENA[DI+B_FIELD], A_LE-1
		ROLL	ARENA[DI+B_FIELD], A_LE
		CALL	SIGNS_DI_MW

GO01:		CMP	B_AD_MODE, ADI
		JNZ	GO02
		MOV	DI, INSTR_REG[B_FIELD]
		ADD	DI, MYPC
		ROLL	DI, A_LE
		SHL	DI, 1
		shl    di,1
		shl    di,1
		ADD	ARENA[DI+B_FIELD], A_LE-1
		ROLL	ARENA[DI+B_FIELD], A_LE
		CALL	SIGNS_DI_MW

GO02:		MOV	BX, CURR_PL
		MOV	DI, Q_PTR[BX]		; INC QUEUE[Q_PTR[CURR_PL]]
		INC	QUEUE[DI]		;
		ROLL	QUEUE[DI], A_LE 	;

;-----------------------------------------------
;	     4. Instruction execution	       |
;-----------------------------------------------
		MOV	BX, CURR_PL
		CMP	DIE_ON_ENEMY_WD, NO
		JZ	GO_DAT

		CMP	MW_OWNER, 0
		JZ	GO_DAT
		SHR	BX, 1
		INC	BX
		CMP	MW_OWNER, BX
		MOV	BX, CURR_PL
		JNZ	ENEMY_AREA

GO_DAT: 	CMP	CM_CODE, CM_DAT
		JNZ	GO_MOV

ENEMY_AREA:	MOV	CX, Q_BEGIN[BX]
		ADD	CX, Q_LE[BX]
		SUB	CX, Q_PTR[BX]
		SUB	CX, 2
		CMP	CX, 0
		JZ	BRANCH_DIES
		MOV	DI, Q_PTR[BX]
LOOP04: 	MOVE	QUEUE[DI], QUEUE[DI+2]
		INC	DI
		INC	DI
		DEC	CX
		LOOP	LOOP04

BRANCH_DIES:	SUB	Q_LE[BX], 2
		SUB	Q_PTR[BX], 2
		JMP	ONE_STEP_END

;-----------------------------------------------
GO_MOV: 	CMP	CM_CODE, CM_MOV
		JNZ	GO_ADD
		CMP	A_AD_MODE, IMM
		JNZ	NO_IMM_ADAT
		MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		MOVE	ARENA[DI+B_FIELD], A_EO_FIELD
		MOV	ARENA[DI+A_FIELD], 0
		MOV	ARENA_B[DI+MW_HEAD+1], CM_DAT
		CALL	SIGNS_DI_MW
		JMP	ONE_STEP_END
NO_IMM_ADAT:	MOV	SI, A_EO_LOC
		MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		SHL	SI, 1
		shl    si,1
		shl    si,1
		MOV	AL, ARENA_B[SI+MW_HEAD+1]
		MOV	ARENA_B[DI+MW_HEAD+1], AL
		MOVE	ARENA[DI+AD_MODE], ARENA[SI+AD_MODE]
		MOVE	ARENA[DI+A_FIELD], ARENA[SI+A_FIELD]
		MOVE	ARENA[DI+B_FIELD], ARENA[SI+B_FIELD]
		CALL	SIGNS_DI_MW
		JMP	ONE_STEP_END

;-----------------------------------------------
GO_ADD: 	CMP	CM_CODE, CM_ADD
		JNZ	GO_SUB
		MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		MOV	SI, A_EO_FIELD
		ADD	ARENA[DI+B_FIELD], SI
		ROLL	ARENA[DI+B_FIELD], A_LE
		CALL	SIGNS_DI_MW
		JMP	ONE_STEP_END

;-----------------------------------------------
GO_SUB: 	CMP	CM_CODE, CM_SUB
		JNZ	GO_JMP
		MOV	DI, A_LE
		SUB	DI, A_EO_FIELD
		MOV	A_EO_FIELD, DI
		MOV	CM_CODE, CM_ADD
		JMP	GO_ADD

;-----------------------------------------------
GO_JMP: 	CMP	CM_CODE, CM_JMP
		JNZ	GO_JMZ
		MOV	DI, Q_PTR[BX]
		MOVE	QUEUE[DI], A_EO_LOC
		JMP	ONE_STEP_END

;-----------------------------------------------
GO_JMZ: 	CMP	CM_CODE, CM_JMZ
		JNZ	GO_JMN
		CMP	B_EO_FIELD, 0
		JNZ	GO09
		MOV	CM_CODE, CM_JMP
		JMP	GO_JMP
GO09:		JMP	ONE_STEP_END

;-----------------------------------------------
GO_JMN: 	CMP	CM_CODE, CM_JMN
		JNZ	GO_DJN
		CMP	B_EO_FIELD, 0
		JZ	GO10
		MOV	CM_CODE, CM_JMP
		JMP	GO_JMP
GO10:		JMP	ONE_STEP_END

;-----------------------------------------------
GO_DJN: 	CMP	CM_CODE, CM_DJN
		JNZ	GO_CMP
		MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		ADD	ARENA[DI+B_FIELD], A_LE-1
		ROLL	ARENA[DI+B_FIELD], A_LE
		CALL	SIGNS_DI_MW
		ADD	B_EO_FIELD, A_LE-1
		ROLL	B_EO_FIELD, A_LE
		MOV	CM_CODE, CM_JMN
		JMP	GO_JMN

;-----------------------------------------------
GO_CMP: 	CMP	CM_CODE, CM_CMP
		JNZ	GO_SPL
		CMP	A_AD_MODE, IMM
		JZ	IS_IMM_ADAT
		MOV	SI, A_EO_LOC
		MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		SHL	SI, 1
		shl    si,1
		shl    si,1
		MOV	AL, ARENA_B[DI+MW_HEAD+1]
		CMP	AL, ARENA_B[SI+MW_HEAD+1]
		JNZ	NOT_EQUAL
		COMP	ARENA[DI+AD_MODE], ARENA[SI+AD_MODE]
		JNZ	NOT_EQUAL
		COMP	ARENA[DI+A_FIELD], ARENA[SI+A_FIELD]
		JNZ	NOT_EQUAL
		COMP	ARENA[DI+B_FIELD], ARENA[SI+B_FIELD]
		JNZ	NOT_EQUAL
		JMP	EQUAL

IS_IMM_ADAT:	MOV	DI, B_EO_LOC
		SHL	DI, 1
		shl    di,1
		shl    di,1
		COMP	A_EO_FIELD, ARENA[DI+B_FIELD]
		JNZ	NOT_EQUAL

EQUAL:		MOV	DI, Q_PTR[BX]
		INC	QUEUE[DI]
		ROLL	QUEUE[DI], A_LE

NOT_EQUAL:	JMP	ONE_STEP_END

;-----------------------------------------------
GO_SPL: 	CMP	CM_CODE, CM_SPL
		JNZ	GO_NONE
		MOV	DI, Q_LE[BX]
		CMP	DI, Q_LE_MAX
		JGE	ONE_STEP_END
		MOV	SI, Q_BEGIN[BX]
		ADD	SI, Q_LE[BX]
		MOVE	QUEUE[SI], A_EO_LOC
		INC	Q_LE[BX]
		INC	Q_LE[BX]
		JMP	ONE_STEP_END

;-----------------------------------------------
GO_NONE:	JMP	CW_MARS_EXIT

;-----------------------------------------------
NO_WINNER:	CMP	WIN_STR_OUT_YET, YES
		JZ	GO_NW_01
		MOV	CS:KEY_PRESS, NO
LOOP_WAIT4KEY:	CMP	CS:KEY_PRESS, YES
		JNZ	LOOP_WAIT4KEY
		CUR_POS 24, 0
		WRSTR	NO_WINNER_STR
GO_NW_01:	MOVDW	STEPS_COUNT_HI, STEPS_COUNT_LO, NR_OF_STEPS_HI, NR_OF_STEPS_LO
		JMP	CW_MARS_EXIT

;-----------------------------------------------
;	    5. Who comes next ? 	       |
;-----------------------------------------------
ONE_STEP_END:
		MOV	BX, CURR_PL
		CMP	Q_LE[BX], 0
		JE	IT_DIES
		INC	C_PL_Xth_TIME
		COMP	C_PL_Xth_TIME, PL_AT_A_TIME[BX]
		JL	ONCE_AGAIN
		JMP	OTHERS_TURN
ONCE_AGAIN:	JMP	NOT_DEAD_YET

IT_DIES:	MOV	BATTLE_P_ALIVE[BX], NO
		CMP	WIN_STR_OUT_YET, YES
		JZ	OTHER_DIED_TOO
		MOV	WIN_STR_OUT_YET, YES
		CMP	GRAPHIC_DISPLAY, YES
		JNZ	GO_667
		CALL	GRAFCLOSE
		MOV	GRAPHIC_DISPLAY, NO
GO_667: 	CUR_POS 24, 0
		WRSTR	IS_WINNER_STR
		MOV	BX, 0
		CMP	CURR_PL, 2
		JZ	GO145
		MOV	BX, 9
GO145:		WRSTR	PROG_NAME[BX]
		MOV	CS:ENTER_PRESS, YES
		JMP	OTHERS_TURN

OTHER_DIED_TOO: CUR_POS 24, 49
		WRSTR	ALSO_DIED_STR
		MOV	CS:ENTER_PRESS, YES
		MOV	BOTH_DIED, YES
		JMP	CW_MARS_EXIT

;-----------------------------------------------
OTHERS_TURN:

GO_00:		CMP	DOWN_COUNT, YES
		JNZ	GO_MARS_30
		SUBDW	STEPS_COUNT_HI, STEPS_COUNT_LO, 0, 1
		CMP	STEPS_COUNT_HI, 0
		JNZ	GO_MARS_30
		CMP	STEPS_COUNT_LO, 0
		JNZ	GO_MARS_30
		JMP	NO_WINNER

GO_MARS_30:
		MOV	C_PL_Xth_TIME, 0
		MOV	DI, 2
		SUB	DI, CURR_PL
		CMP	BATTLE_P_ALIVE[DI], YES
		JNZ	NOT_DEAD_YET
OTHER_ALIVE:	MOV	CURR_PL, DI

NOT_DEAD_YET:	MOV	BX, CURR_PL
		ADD	Q_PTR[BX], 2
		MOV	SI, Q_BEGIN[BX]
		SUB	Q_PTR[BX], SI
		ROLL	Q_PTR[BX], Q_LE[BX]
		ADD	Q_PTR[BX], SI
		MOV	DI, Q_PTR[BX]
		MOVE	MYPC, QUEUE[DI]
		MOVE	A_MYPC, MYPC
		SHL	A_MYPC, 1	; BYTE-BAN ARENA INDEX
		SHL	A_MYPC, 1	; BYTE-BAN ARENA INDEX
		SHL	A_MYPC, 1	; BYTE-BAN ARENA INDEX

		CMP	CS:STATUS, YES
		JZ	WR_STATUS_01
		JMP	CW_MARS_EXIT
WR_STATUS_01:	CMP	GRAPHIC_DISPLAY, YES
		JNZ	WR_STATUS
		JMP	CW_MARS_EXIT
WR_STATUS:	WRNUM_2SCR PR_OWN[0], 212
		WRNUM_2SCR PR_OWN[2], 230
		WRDWNUM_2SCR STEPS_COUNT_HI, STEPS_COUNT_LO, 3980

CW_MARS_EXIT:
		popam
		RET

MARS		ENDP


