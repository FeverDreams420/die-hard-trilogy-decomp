/* func_8002936C: Return the largest of SZ1, SZ2, SZ3 >> 2.
 *
 * Hand-written: the three mfc2 reads follow each other with no load-delay
 * nop, which GCC and ASPSX always put there.
 */
glabel func_8002936C
    mfc2       $v0, $17
    mfc2       $t1, $18
    mfc2       $t2, $19
    nop
    slt        $v1, $v0, $t1
    beqz       $v1, .L8002938C
     nop
    addu       $v0, $t1, $zero
  .L8002938C:
    slt        $v1, $v0, $t2
    beqz       $v1, .L8002939C
     nop
    addu       $v0, $t2, $zero
  .L8002939C:
    jr         $ra
     sra       $v0, $v0, 2
endlabel func_8002936C
