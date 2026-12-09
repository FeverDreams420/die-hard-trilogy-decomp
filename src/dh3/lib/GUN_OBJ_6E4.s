/* GUN_OBJ_6E4: VBlank interrupt handler (installed by GUN_OBJ_9EC): read both
 * controller ports, then collect the light-gun samples if the gun is on.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_6E4
    lui        $t6, %hi(D_800B5AC4)
    lw         $t6, %lo(D_800B5AC4)($t6)
    addiu      $sp, $sp, -0x18
    beqz       $t6, .L8001DC2C
     sw        $ra, 0x14($sp)
    jal        GUN_OBJ_C8
     addu      $a0, $zero, $zero
    jal        GUN_OBJ_C8
     addiu     $a0, $zero, 0x1
    lui        $t7, %hi(D_800B5B7E)
    lb         $t7, %lo(D_800B5B7E)($t7)
    nop
    beqz       $t7, .L8001DC2C
     nop
    lui        $a0, %hi(D_800B5B7D)
    lb         $a0, %lo(D_800B5B7D)($a0)
    jal        GUN_OBJ_5D0
     nop
  .L8001DC2C:
    lui        $t8, %hi(D_800B5CF0)
    lw         $t8, %lo(D_800B5CF0)($t8)
    nop
    beqz       $t8, .L8001DC54
     lw        $ra, 0x14($sp)
    lui        $t0, %hi(D_80087A0C)
    lw         $t0, %lo(D_80087A0C)($t0)
    addiu      $t9, $zero, -0x2
    sw         $t9, 0x0($t0)
    lw         $ra, 0x14($sp)
  .L8001DC54:
    addiu      $sp, $sp, 0x18
    jr         $ra
     addu      $v0, $zero, $zero
endlabel GUN_OBJ_6E4
