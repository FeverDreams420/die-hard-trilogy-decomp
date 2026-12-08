/* StopPAD: Stop controller reading: remove the interrupt record.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel StopPAD
    addiu      $sp, $sp, -0x18
    sw         $ra, 0x14($sp)
    jal        func_8006B3C0
     nop
    addiu      $a0, $zero, 0x3
    jal        ChangeClearRCnt
     addiu     $a1, $zero, 0x1
    lui        $a1, %hi(D_800A2CB4)
    addiu      $a1, $a1, %lo(D_800A2CB4)
    jal        SysDeqIntRP
     addiu     $a0, $zero, 0x1
    jal        func_8006B3D0
     nop
    lw         $ra, 0x14($sp)
    addiu      $sp, $sp, 0x18
    jr         $ra
     nop
endlabel StopPAD
