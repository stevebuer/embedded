;--------------------------------------------------------
; File Created by SDCC : free open source ANSI-C Compiler
; Version 4.2.0 #13081 (Linux)
;--------------------------------------------------------
	.module command
	.optsdcc -mstm8
	
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _get_ticks
	.globl _Toggle
	.globl _memset
	.globl _putchar
	.globl _puts
	.globl _printf
	.globl _cmd_buf
	.globl _init_cmd
	.globl _process_cmd
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area DATA
_arg_stack:
	.ds 8
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area INITIALIZED
_cmd_buf::
	.ds 1
_arg_sp:
	.ds 1
;--------------------------------------------------------
; absolute external ram data
;--------------------------------------------------------
	.area DABS (ABS)

; default segment ordering for linker
	.area HOME
	.area GSINIT
	.area GSFINAL
	.area CONST
	.area INITIALIZER
	.area CODE

;--------------------------------------------------------
; global & static initialisations
;--------------------------------------------------------
	.area HOME
	.area GSINIT
	.area GSFINAL
	.area GSINIT
;--------------------------------------------------------
; Home
;--------------------------------------------------------
	.area HOME
	.area HOME
;--------------------------------------------------------
; code
;--------------------------------------------------------
	.area CODE
;	../command.c: 27: static void stack_clear()
;	-----------------------------------------
;	 function stack_clear
;	-----------------------------------------
_stack_clear:
;	../command.c: 29: memset(arg_stack, 0, sizeof(arg_stack));
	push	#0x08
	push	#0x00
	clrw	x
	pushw	x
	ldw	x, #(_arg_stack+0)
	call	_memset
;	../command.c: 30: arg_sp = 0;
	clr	_arg_sp+0
;	../command.c: 31: }
	ret
;	../command.c: 33: static void stack_push()
;	-----------------------------------------
;	 function stack_push
;	-----------------------------------------
_stack_push:
;	../command.c: 35: if (arg_sp == USER_STACK_SIZE)
	ld	a, _arg_sp+0
	cp	a, #0x08
	jrne	00102$
	ret
	jra	00102$
;	../command.c: 36: return;
	ret
00102$:
;	../command.c: 40: arg_stack[arg_sp++] = cmd_buf - 48;
	ld	a, _arg_sp+0
	inc	_arg_sp+0
	clrw	x
	ld	xl, a
	addw	x, #(_arg_stack+0)
	ld	a, _cmd_buf+0
	sub	a, #0x30
	ld	(x), a
;	../command.c: 41: }
	ret
;	../command.c: 43: static void stack_plus()
;	-----------------------------------------
;	 function stack_plus
;	-----------------------------------------
_stack_plus:
	push	a
;	../command.c: 47: a = arg_stack[--arg_sp];
	dec	_arg_sp+0
	clrw	x
	ld	a, _arg_sp+0
	ld	xl, a
	ld	a, (_arg_stack+0, x)
	ld	(0x01, sp), a
;	../command.c: 48: b = arg_stack[--arg_sp];
	dec	_arg_sp+0
	clrw	x
	ld	a, _arg_sp+0
	ld	xl, a
	addw	x, #(_arg_stack+0)
	ld	a, (x)
;	../command.c: 50: arg_stack[arg_sp++] = a + b;
	exg	a, xl
	ld	a, _arg_sp+0
	exg	a, xl
	inc	_arg_sp+0
	rlwa	x
	clr	a
	rrwa	x
	addw	x, #(_arg_stack+0)
	add	a, (0x01, sp)
	ld	(x), a
;	../command.c: 51: }
	pop	a
	ret
;	../command.c: 53: static void stack_mult()
;	-----------------------------------------
;	 function stack_mult
;	-----------------------------------------
_stack_mult:
;	../command.c: 57: a = arg_stack[--arg_sp];
	dec	_arg_sp+0
	clrw	x
	ld	a, _arg_sp+0
	ld	xl, a
	ld	a, (_arg_stack+0, x)
	ld	yl, a
;	../command.c: 58: b = arg_stack[--arg_sp];
	dec	_arg_sp+0
	clrw	x
	ld	a, _arg_sp+0
	ld	xl, a
	addw	x, #(_arg_stack+0)
	ld	a, (x)
;	../command.c: 60: arg_stack[arg_sp++] = a * b;
	exg	a, xl
	ld	a, _arg_sp+0
	exg	a, xl
	inc	_arg_sp+0
	rlwa	x
	clr	a
	rrwa	x
	addw	x, #(_arg_stack+0)
	mul	y, a
	ld	a, yl
	ld	(x), a
;	../command.c: 61: }
	ret
;	../command.c: 63: static void stack_dup()
;	-----------------------------------------
;	 function stack_dup
;	-----------------------------------------
_stack_dup:
;	../command.c: 67: a = arg_stack[arg_sp - 1];
	ld	a, _arg_sp+0
	dec	a
	ld	xl, a
	rlc	a
	clr	a
	sbc	a, #0x00
	ld	xh, a
	addw	x, #(_arg_stack+0)
	ld	a, (x)
;	../command.c: 69: arg_stack[arg_sp++] = a;
	exg	a, xl
	ld	a, _arg_sp+0
	exg	a, xl
	inc	_arg_sp+0
	rlwa	x
	clr	a
	rrwa	x
	ld	(_arg_stack+0, x), a
;	../command.c: 70: }
	ret
;	../command.c: 72: static void stack_pop()
;	-----------------------------------------
;	 function stack_pop
;	-----------------------------------------
_stack_pop:
;	../command.c: 76: if (arg_sp == 0) {
	tnz	_arg_sp+0
	jrne	00102$
;	../command.c: 78: putchar('-'); putchar('1'); putchar('\n');
	ldw	x, #0x002d
	call	_putchar
	ldw	x, #0x0031
	call	_putchar
	ldw	x, #0x000a
;	../command.c: 79: return;
	jp	_putchar
00102$:
;	../command.c: 82: c = (char) arg_stack[--arg_sp];
	dec	_arg_sp+0
	clrw	x
	ld	a, _arg_sp+0
	ld	xl, a
	ld	a, (_arg_stack+0, x)
;	../command.c: 84: c += 48;
	add	a, #0x30
;	../command.c: 86: putchar(c); putchar('\n');
	clrw	x
	ld	xl, a
	call	_putchar
	ldw	x, #0x000a
;	../command.c: 87: }
	jp	_putchar
;	../command.c: 91: static char * format_integer(uint8_t n)
;	-----------------------------------------
;	 function format_integer
;	-----------------------------------------
_format_integer:
;	../command.c: 94: return "";
	ldw	x, #(___str_0+0)
;	../command.c: 95: }
	ret
;	../command.c: 99: static void print_systick()
;	-----------------------------------------
;	 function print_systick
;	-----------------------------------------
_print_systick:
;	../command.c: 101: printf("systick: %d", get_ticks());
	call	_get_ticks
	pushw	x
	pushw	y
	push	#<(___str_1+0)
	push	#((___str_1+0) >> 8)
	call	_printf
	addw	sp, #6
;	../command.c: 102: }
	ret
;	../command.c: 106: static void led_control()
;	-----------------------------------------
;	 function led_control
;	-----------------------------------------
_led_control:
;	../command.c: 109: }
	ret
;	../command.c: 113: void init_cmd()
;	-----------------------------------------
;	 function init_cmd
;	-----------------------------------------
_init_cmd:
;	../command.c: 115: puts("ver 0.1 init\n");
	ldw	x, #(___str_2+0)
;	../command.c: 116: }
	jp	_puts
;	../command.c: 118: void process_cmd()
;	-----------------------------------------
;	 function process_cmd
;	-----------------------------------------
_process_cmd:
;	../command.c: 120: switch (cmd_buf) {
	ld	a, _cmd_buf+0
	cp	a, #0x2a
	jrne	00208$
	jp	_stack_mult
00208$:
	cp	a, #0x2b
	jrne	00211$
	jp	_stack_plus
00211$:
	cp	a, #0x2e
	jrne	00214$
	jp	_stack_pop
00214$:
	cp	a, #0x30
	jrne	00217$
	jp	_stack_push
00217$:
	cp	a, #0x31
	jrne	00220$
	jp	_stack_push
00220$:
	cp	a, #0x32
	jrne	00223$
	jp	_stack_push
00223$:
	cp	a, #0x33
	jrne	00226$
	jp	_stack_push
00226$:
	cp	a, #0x34
	jrne	00229$
	jp	_stack_push
00229$:
	cp	a, #0x35
	jrne	00232$
	jp	_stack_push
00232$:
	cp	a, #0x36
	jrne	00235$
	jp	_stack_push
00235$:
	cp	a, #0x37
	jrne	00238$
	jp	_stack_push
00238$:
	cp	a, #0x38
	jrne	00241$
	jp	_stack_push
00241$:
	cp	a, #0x39
	jrne	00244$
	jp	_stack_push
00244$:
	cp	a, #0x63
	jrne	00247$
	jp	_stack_clear
00247$:
	cp	a, #0x64
	jrne	00250$
	jp	_stack_dup
00250$:
	cp	a, #0x6c
	jrne	00253$
	jp	_Toggle
00253$:
	cp	a, #0x74
	jrne	00118$
;	../command.c: 122: case 'c':
;	../command.c: 123: stack_clear();
;	../command.c: 124: break;
;	../command.c: 126: case 'd':
;	../command.c: 127: stack_dup();
;	../command.c: 128: break;
;	../command.c: 130: case 'l':
;	../command.c: 132: Toggle();
;	../command.c: 133: break;
;	../command.c: 135: case 't':
;	../command.c: 136: print_systick();
;	../command.c: 137: break;
;	../command.c: 140: case '5': case '6': case '7': case '8': case '9':
;	../command.c: 142: stack_push();
;	../command.c: 143: break;
;	../command.c: 145: case '+':
;	../command.c: 146: stack_plus();
;	../command.c: 147: break;
;	../command.c: 149: case '*':
;	../command.c: 150: stack_mult();
;	../command.c: 151: break;
;	../command.c: 153: case '.':
;	../command.c: 154: stack_pop();
;	../command.c: 155: break;
	jp	_print_systick
;	../command.c: 157: default:
00118$:
;	../command.c: 158: putchar('?'); putchar('\n');
	ldw	x, #0x003f
	call	_putchar
	ldw	x, #0x000a
;	../command.c: 160: }
;	../command.c: 161: }
	jp	_putchar
	.area CODE
	.area CONST
	.area CONST
___str_0:
	.db 0x00
	.area CODE
	.area CONST
___str_1:
	.ascii "systick: %d"
	.db 0x00
	.area CODE
	.area CONST
___str_2:
	.ascii "ver 0.1 init"
	.db 0x0a
	.db 0x00
	.area CODE
	.area INITIALIZER
__xinit__cmd_buf:
	.db #0x00	; 0
__xinit__arg_sp:
	.db #0x00	; 0
	.area CABS (ABS)
