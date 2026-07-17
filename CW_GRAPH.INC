

;----------------------------------
;	Hercules graphics	  ;
;----------------------------------

;------------------------------------------------------------------------------
;
; Signs the DI mars-word, and counts the banners of battle-programs
; ===== 		  ==========
;
;	It smashes: AX

SIGNS_GRAPH	PROC
		pusham

		MOV	DX, CURR_PL
		SHR	DL, 1
		INC	DL
		MOV	DH, ARENA_B[DI+MW_HEAD]
		MOV	ARENA_B[DI+MW_HEAD], DL
		SHR	DI, 1
		SHR	DI, 1
		SHR	DI, 1
		mov	ax,di
		LEA	BX, URES
		CMP	DL, 0
		JZ	TOVV
		cmp	dl,1
		je	ellle
		lea	bx,pepita
		jmp	tovv
	ellle:	lea	bx,tele

	 tovv:	call	PATTERN
		MOVE	ES, MYARENA
		MOV	DI, CURR_PL
		CMP	DH, DL
		JZ	GO147
		CMP	DH, 0
		JZ	GO148
		MOV	SI, 2
		SUB	SI, DI
		DEC	PR_OWN[SI]
GO148:		INC	PR_OWN[DI]
GO147:
		popam
		RET
SIGNS_GRAPH	ENDP

;-----------------------------------------------------------------------------
;
;
;
GRAFOPEN       proc
	       jmp elej1
hires	       db 35h,2dh,2eh,07h,5bh,02h,58h,58h,02h,03h,00,00,0,0 ;0-11db
					       ;adatok megnyitashoz
      elej1:   pusham
	       pushf
	       push es

	       CALL	SAVE_SCREEN_01

	       mov ax,0b000h			    ;grafikus kepernyo 0 old.
	       mov es,ax

	       mov dx,3bfh
	       mov al,3
	       out dx,al
	       mov dx,3b8h
	       mov al,2
	       out dx,al		       ;video ki!!
	       xor bx,bx
vvissza:       mov dx,3b4h
	       mov al,bl
	       out dx,al
	       mov dx,3b5h
	       mov al,cs:hires[bx]
	       out dx,al
	       inc bl
	       cmp bl,11			    ;12 db adatot atmasol
	       jna vvissza
	       mov dx,3b8h
	       mov al,00001010b 		      ;0. grafikus oldal
	       out dx,al			;video be
	       xor bx,bx
fest:
	       MOVE ES:[BX], GRAPH_SCREEN[BX]
	       add bx,2
	       cmp bx,08000h
	       jB  fest

gropex:        pop es
	       popf
	       popam

	       ret
GRAFOPEN       endp
;-----------------------------------------------------------------------------
;
GRAFCLOSE      proc
	       jmp elej2
alfanum        db 61h,50h,52h,0fh,19h,06h,19h,19h,02h,0dh,0bh,0ch,0,0 ;0-11db
					      ;adatok zarashoz
    elej2:     pusham
	       pushf
	       PUSH	ES
	       MOVE	ES, 0B000H

	       xor bx,bx
fest2:
	       MOVE GRAPH_SCREEN[BX], ES:[BX]
	       add bx,2
	       cmp bx,08000h
	       jB  fest2

	       mov dx,3bfh
	       mov al,0
	       out dx,al
	       mov dx,3b8h
	       mov al,0
	       out dx,al		       ;video ki!!
	       xor bx,bx
vvissza1:      mov dx,3b4h
	       mov al,bl
	       out dx,al
	       mov dx,3b5h
	       mov al,cs:alfanum[bx]
	       out dx,al
	       inc bl
	       cmp bl,11			    ;12 db adatot atmasol
	       jna vvissza1
	       mov dx,3b8h
	       mov al,08h
	       out dx,al			;video be
	       CUR_SIZE 16, 0

	       CALL	LOAD_SCREEN_01

grclex:        POP	ES
	       popf
	       popam

	       ret
GRAFCLOSE      endp

;-------------------------------------------------------------------------------
;
PATTERN 	proc				    ;megfelelo abrat kirajzol
						    ;sorszam : ax [0..7829]
						    ;abratipus cime : bx
		cmp	ax,7829
		ja	tulsok

		pushf
		pusham
		push	  es
		mov	  cx,0b000h
		mov	  es,cx 		       ;grafika a 0.oldalra

							 ;abra	 pozicioja
		mov	  di,ax

		mov	  al,[bx]		     ;abra elso sora
		mov	  es:[di],al
		mov	  al,[bx+1]		     ;	   masodik
		mov	  es:[di+2000h],al
		mov	  al,[bx+2]		     ;	   harmadik
		mov	  es:[di+4000h],al
		mov	  al,[bx+3]		     ;	   negyedik
		mov	  es:[di+6000h],al

		pop	   es
		popam
		popf

      tulsok:	ret


PATTERN 	endp

