/* GUN_OBJ_970: Check whether the pending interrupt is VBlank, for the interrupt
 * dispatcher; on BIOS type 2 it also acknowledges 0x1F802030.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_970
    lui        $v0, %hi(D_80089534)
    lw         $v0, %lo(D_80089534)($v0)
    nop
    lw         $t6, 0x4($v0)
    nop
    andi       $t7, $t6, 0x1
    beqz       $t7, .L8001DEA4
     nop
    lw         $t8, 0x0($v0)
    nop
    andi       $t9, $t8, 0x1
    bnez       $t9, .L8001DEAC
     nop
  .L8001DEA4:
    jr         $ra
     addu      $v0, $zero, $zero
  .L8001DEAC:
    lui        $t0, %hi(D_800B68EC)
    lw         $t0, %lo(D_800B68EC)($t0)
    addiu      $at, $zero, 0x2
    bne        $t0, $at, .L8001DEE4
     addiu     $v0, $zero, 0x1
    lui        $v0, %hi(D_80089550)
    lw         $v0, %lo(D_80089550)($v0)
    addiu      $t1, $zero, 0x2
    sh         $t1, 0x0($v0)
    lhu        $t2, 0x2($v0)
    nop
    ori        $t3, $t2, 0x2
    sh         $t3, 0x2($v0)
    addiu      $v0, $zero, 0x1
  .L8001DEE4:
    jr         $ra
     nop
endlabel GUN_OBJ_970
