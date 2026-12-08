/* check_machine: Identify the BIOS from the word at 0xBFC00104: 1 for 3 or 0x2500,
 * 2 for 0x2000, -1 otherwise.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel check_machine
    lui        $t6, %hi(D_BFC00104)
    lw         $v0, %lo(D_BFC00104)($t6)
    addiu      $at, $zero, 0x3
    bne        $v0, $at, .L8001E440
     addiu     $at, $zero, 0x2000
    jr         $ra
     addiu     $v0, $zero, 0x1
    addiu      $at, $zero, 0x2000
  .L8001E440:
    bne        $v0, $at, .L8001E454
     addiu     $at, $zero, 0x2500
    jr         $ra
     addiu     $v0, $zero, 0x2
    addiu      $at, $zero, 0x2500
  .L8001E454:
    bne        $v0, $at, .L8001E468
     addiu     $v0, $zero, -0x1
    jr         $ra
     addiu     $v0, $zero, 0x1
    addiu      $v0, $zero, -0x1
  .L8001E468:
    jr         $ra
     nop
endlabel check_machine
