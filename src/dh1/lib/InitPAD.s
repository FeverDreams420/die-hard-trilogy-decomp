/* InitPAD: Set up controller reading: print the library banner, receive buffers and
 * sizes (a0..a3, cleared with bzero), the interrupt record.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel InitPAD
    addiu      $sp, $sp, -0x20
    sw         $a1, 0x24($sp)
    sw         $a0, 0x20($sp)
    lui        $a1, %hi(D_8007C208)
    sw         $ra, 0x1C($sp)
    lw         $a1, %lo(D_8007C208)($a1)
    lui        $a0, %hi(D_8007C254)
    sw         $a2, 0x28($sp)
    sw         $a3, 0x2C($sp)
    jal        printf
     addiu     $a0, $a0, %lo(D_8007C254)
    lui        $at, %hi(D_800A2CD0)
    jal        GUN_OBJ_BBC
     sw        $zero, %lo(D_800A2CD0)($at)
    addu       $a0, $zero, $zero
    addu       $a1, $zero, $zero
    addu       $a2, $zero, $zero
    jal        SendPAD
     addu      $a3, $zero, $zero
    lw         $a0, 0x20($sp)
    lw         $t6, 0x28($sp)
    lui        $at, %hi(D_800A2CD4)
    lw         $a1, 0x24($sp)
    lw         $t7, 0x2C($sp)
    sw         $a0, %lo(D_800A2CD4)($at)
    sw         $t6, %lo(D_800A2CD8)($at)
    lui        $at, %hi(D_800A2CE4)
    sw         $a1, %lo(D_800A2CE4)($at)
    jal        bzero
     sw        $t7, %lo(D_800A2CE8)($at)
    lw         $a0, 0x28($sp)
    lw         $a1, 0x2C($sp)
    jal        bzero
     nop
    jal        GUN_OBJ_9EC
     nop
    jal        GUN_OBJ_BAC
     nop
    lw         $ra, 0x1C($sp)
    addiu      $sp, $sp, 0x20
    jr         $ra
     addiu     $v0, $zero, 0x1
endlabel InitPAD
