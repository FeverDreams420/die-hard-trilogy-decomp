/* func_800293F0: Return the smallest of SZ0, SZ1, SZ2, SZ3 >> 3.
 *
 * Hand-written: the four mfc2 reads follow each other with no load-delay
 * nop, which GCC and ASPSX always put there.
 */
glabel func_800293F0
    mfc2       $v0, $16
    mfc2       $t1, $17
    mfc2       $t2, $18
    mfc2       $t3, $19
    nop
    slt        $v1, $t1, $v0
    beqz       $v1, .L80029414
     nop
    addu       $v0, $t1, $zero
  .L80029414:
    slt        $v1, $t2, $v0
    beqz       $v1, .L80029424
     nop
    addu       $v0, $t2, $zero
  .L80029424:
    slt        $v1, $t3, $v0
    beqz       $v1, .L80029434
     nop
    addu       $v0, $t3, $zero
  .L80029434:
    jr         $ra
     sra       $v0, $v0, 3
endlabel func_800293F0
