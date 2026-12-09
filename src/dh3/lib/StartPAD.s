/* StartPAD: Start controller reading: reset the port, install the interrupt record
 * for VBlank and enable IRQ 0.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel StartPAD
    addiu      $sp, $sp, -0x18
    sw         $ra, 0x14($sp)
    jal        GUN_OBJ_18
     nop
    jal        func_8007F2B4
     nop
    lui        $a1, %hi(D_800B5AB4)
    addiu      $a1, $a1, %lo(D_800B5AB4)
    jal        SysDeqIntRP
     addiu     $a0, $zero, 0x1
    lui        $a1, %hi(D_800B5AB4)
    addiu      $a1, $a1, %lo(D_800B5AB4)
    jal        SysEnqIntRP
     addiu     $a0, $zero, 0x1
    lui        $v0, %hi(D_80087A0C)
    lw         $v0, %lo(D_80087A0C)($v0)
    addiu      $t6, $zero, -0x2
    sw         $t6, 0x0($v0)
    lw         $t7, 0x4($v0)
    addu       $a0, $zero, $zero
    ori        $t8, $t7, 0x1
    jal        GUN_OBJ_0
     sw        $t8, 0x4($v0)
    addiu      $a0, $zero, 0x3
    jal        ChangeClearRCnt
     addu      $a1, $zero, $zero
    jal        func_8007F53C
     nop
    lw         $ra, 0x14($sp)
    addiu      $sp, $sp, 0x18
    jr         $ra
     addiu     $v0, $zero, 0x1
endlabel StartPAD
