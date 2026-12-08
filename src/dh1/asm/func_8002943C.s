/* func_8002943C: Return the largest of SZ0, SZ1, SZ2, SZ3 >> 2.
 *
 * Hand-written: the four mfc2 reads follow each other with no load-delay
 * nop, which GCC and ASPSX always put there.
 */
glabel func_8002943C
    mfc2       $v0, $16
    mfc2       $t1, $17
    mfc2       $t2, $18
    mfc2       $t3, $19
    nop
    slt        $v1, $v0, $t1
    beqz       $v1, .L80029460
     nop
    addu       $v0, $t1, $zero
  .L80029460:
    slt        $v1, $v0, $t2
    beqz       $v1, .L80029470
     nop
    addu       $v0, $t2, $zero
  .L80029470:
    slt        $v1, $v0, $t3
    beqz       $v1, .L80029480
     nop
    addu       $v0, $t3, $zero
  .L80029480:
    jr         $ra
     sra       $v0, $v0, 2
endlabel func_8002943C
