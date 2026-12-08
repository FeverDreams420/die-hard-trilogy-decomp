/* func_800293A4: Return the largest of SZ0, SZ1, SZ2, SZ3 >> 3.
 *
 * Hand-written: the four mfc2 reads follow each other with no load-delay
 * nop, which GCC and ASPSX always put there.
 */
glabel func_800293A4
    mfc2       $v0, $16
    mfc2       $t1, $17
    mfc2       $t2, $18
    mfc2       $t3, $19
    nop
    slt        $v1, $v0, $t1
    beqz       $v1, .L800293C8
     nop
    addu       $v0, $t1, $zero
  .L800293C8:
    slt        $v1, $v0, $t2
    beqz       $v1, .L800293D8
     nop
    addu       $v0, $t2, $zero
  .L800293D8:
    slt        $v1, $v0, $t3
    beqz       $v1, .L800293E8
     nop
    addu       $v0, $t3, $zero
  .L800293E8:
    jr         $ra
     sra       $v0, $v0, 3
endlabel func_800293A4
