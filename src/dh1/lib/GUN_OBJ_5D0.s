/* GUN_OBJ_5D0: Copy the light-gun samples into the caller's buffer for port a0: the count,
 * then (line - first line, dot) pairs. Then clear the count, re-arm IRQ 10
 * and latch the current line from the timer.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_5D0
    addiu      $sp, $sp, -0x18
    sw         $ra, 0x14($sp)
    jal        _check_gun_flag
     sw        $a0, 0x18($sp)
    lw         $a2, 0x18($sp)
    lui        $t7, %hi(D_800A2D74)
    addiu      $t7, $t7, %lo(D_800A2D74)
    sll        $t6, $a2, 2
    addu       $a3, $t6, $t7
    lw         $t8, 0x0($a3)
    beqz       $v0, .L8001DB94
     sb        $v0, 0x0($t8)
    lw         $t9, 0x0($a3)
    addu       $v0, $zero, $zero
    lb         $t0, 0x0($t9)
    nop
    blez       $t0, .L8001DB8C
     nop
    sll        $t1, $a2, 2
    lui        $a2, %hi(D_800A2D64)
    lui        $t2, %hi(D_800A321C)
    lui        $v1, %hi(D_800A2D5C)
    lui        $a0, %hi(D_800A2D60)
    addiu      $t2, $t2, %lo(D_800A321C)
    lw         $a0, %lo(D_800A2D60)($a0)
    lw         $v1, %lo(D_800A2D5C)($v1)
    lhu        $a2, %lo(D_800A2D64)($a2)
    addu       $a1, $t1, $t2
  .L8001DB40:
    lhu        $t3, 0x0($v1)
    lw         $t5, 0x0($a1)
    sll        $t6, $v0, 2
    subu       $t4, $t3, $a2
    addu       $t7, $t5, $t6
    sh         $t4, 0x0($t7)
    lw         $t0, 0x0($a1)
    lhu        $t8, 0x0($a0)
    sll        $t1, $v0, 2
    addu       $t2, $t0, $t1
    andi       $t9, $t8, 0xFFFF
    sh         $t9, 0x2($t2)
    lw         $t3, 0x0($a3)
    addiu      $v0, $v0, 0x1
    lb         $t5, 0x0($t3)
    addiu      $v1, $v1, 0x2
    slt        $at, $v0, $t5
    bnez       $at, .L8001DB40
     addiu     $a0, $a0, 0x2
  .L8001DB8C:
    jal        _clear_gun_flag
     nop
  .L8001DB94:
    lui        $t6, %hi(D_800A2D7C)
    lb         $t6, %lo(D_800A2D7C)($t6)
    lui        $t4, %hi(D_8007C244)
    lw         $t4, %lo(D_8007C244)($t4)
    lui        $v0, %hi(D_8007C234)
    lui        $at, %hi(D_800A2D7D)
    lw         $v0, %lo(D_8007C234)($v0)
    sb         $t6, %lo(D_800A2D7D)($at)
    lw         $a2, 0x0($t4)
    addiu      $t7, $zero, -0x401
    sw         $t7, 0x0($v0)
    lw         $t8, 0x4($v0)
    lui        $at, %hi(D_800A2D64)
    ori        $t0, $t8, 0x400
    sw         $t0, 0x4($v0)
    lw         $ra, 0x14($sp)
    andi       $a2, $a2, 0xFFFF
    sh         $a2, %lo(D_800A2D64)($at)
    jr         $ra
     addiu     $sp, $sp, 0x18
endlabel GUN_OBJ_5D0
