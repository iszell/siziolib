	#importonce
	#import	"plus4_io_map.inc"
	#import	"iolib_def.inc"

// WARNING! C16STM and TCBM standard loader do not use this!

.macro	plus4load(readbyte, writebyte, sync, hardsync) {
.label	ptr	= iolib.io_loadptr
	stx filename
	sty filename+1
	jsr hardsync
	lda #2			// dummy write: originally perhaps file name length but not used by drive side code
	jsr writebyte
	lda filename
	jsr writebyte
	lda filename+1
	jsr writebyte
	jsr sync

	jsr readbyte2
#if need_loadflag
	bit iolib.io_loadflag
	bpl !+
	lda ptr
!:
#endif
	sta ptr
	pha
	jsr readbyte2
!:
#if need_loadflag
	bit iolib.io_loadflag
	bpl !+
	lda ptr+1
!:
#endif
	sta ptr+1
	pha
!:	ldy #0
loadloop:
	jsr readbyte
	cmp #$ac
	bne storebyte
	jsr readbyte
	cmp #$ac
	beq storebyte
	cmp #$ff
	beq eof
	cmp #$f7
	beq loaderror
	jsr sync
	jmp loadloop
storebyte:
	sta (ptr),Y
	iny
	bne loadloop
	inc ptr+1
	bne loadloop
eof:
	clc
loaderror:
	pla
	sta ptr+1
	pla
	sta ptr
	ldx filename
	ldy filename+1
!:	rts

readbyte2:
	jsr readbyte
	cmp #$ac
	bne !-
	jmp readbyte

filename:
	.byte 0, 0
}
