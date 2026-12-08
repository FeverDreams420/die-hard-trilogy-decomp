/* func_80029334: Return the smallest of SZ1, SZ2, SZ3 >> 3.
 *
 * Hand-written: the three mfc2 reads follow each other with no load-delay
 * nop, which GCC and ASPSX always put there.
 */
glabel func_80029334
    mfc2       $v0, $17
    mfc2       $t1, $18
    mfc2       $t2, $19
    nop
    slt        $v1, $t1, $v0
    beqz       $v1, .L80029354
     nop
    addu       $v0, $t1, $zero
  .L80029354:
    slt        $v1, $t2, $v0
    beqz       $v1, .L80029364
     nop
    addu       $v0, $t2, $zero
  .L80029364:
    jr         $ra
     sra       $v0, $v0, 3
endlabel func_80029334
