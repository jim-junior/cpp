	.file	"arithmetic.cpp"
	.text
	.p2align 4
	.globl	_Z9calculatev
	.type	_Z9calculatev, @function
_Z9calculatev:
.LFB0:
	.cfi_startproc
	endbr64
	movl	$30, %eax
	ret
	.cfi_endproc
.LFE0:
	.size	_Z9calculatev, .-_Z9calculatev
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
