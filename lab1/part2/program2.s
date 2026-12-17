	.file	"program2.c"
	.text
	.section .rdata,"dr"
.LC0:
	.ascii "M\0"
.LC1:
	.ascii "Original array M\0"
.LC2:
	.ascii "Unique elements\0"
	.align 8
.LC3:
	.ascii "Number of unique elements: %d\12\0"
	.text
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp
	.seh_pushreg	%rbp
	subq	$256, %rsp
	.seh_stackalloc	256
	leaq	128(%rsp), %rbp
	.seh_setframe	%rbp, 128
	.seh_endprologue
	call	__main
	leaq	16(%rbp), %rax
	leaq	.LC0(%rip), %r8
	movl	$25, %edx
	movq	%rax, %rcx
	call	input_array
	testl	%eax, %eax
	jne	.L2
	movl	$1, %eax
	jmp	.L4
.L2:
	leaq	-96(%rbp), %rdx
	leaq	16(%rbp), %rax
	movq	%rdx, %r8
	movl	$25, %edx
	movq	%rax, %rcx
	call	get_unique_elements
	movl	%eax, 124(%rbp)
	leaq	16(%rbp), %rax
	leaq	.LC1(%rip), %r8
	movl	$25, %edx
	movq	%rax, %rcx
	call	print_array
	movl	124(%rbp), %edx
	leaq	-96(%rbp), %rax
	leaq	.LC2(%rip), %r8
	movq	%rax, %rcx
	call	print_array
	movl	124(%rbp), %eax
	movl	%eax, %edx
	leaq	.LC3(%rip), %rax
	movq	%rax, %rcx
	call	printf
	movl	$0, %eax
.L4:
	addq	$256, %rsp
	popq	%rbp
	ret
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-mcf-seh, built by Brecht Sanders, r1) 14.2.0"
	.def	input_array;	.scl	2;	.type	32;	.endef
	.def	get_unique_elements;	.scl	2;	.type	32;	.endef
	.def	print_array;	.scl	2;	.type	32;	.endef
	.def	printf;	.scl	2;	.type	32;	.endef
