/* ResetGun: Turn the light gun off: stop sampling, mask IRQ 10 and remove the hooks.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel ResetGun
    addiu      $sp, $sp, -0x18
    sw         $ra, 0x14($sp)
    jal        func_8007FD1C
     nop
    jal        StopGun
     nop
    lui        $v0, %hi(D_80089534)
    lw         $v0, %lo(D_80089534)($v0)
    addiu      $v1, $zero, -0x401
    lw         $t6, 0x4($v0)
    nop
    and        $t7, $t6, $v1
    sw         $t7, 0x4($v0)
    lw         $t8, 0x0($v0)
    nop
    and        $t9, $t8, $v1
    jal        _ExitGun
     sw        $t9, 0x0($v0)
    jal        func_8007FFB4
     nop
    lw         $ra, 0x14($sp)
    addiu      $sp, $sp, 0x18
    jr         $ra
     nop
endlabel ResetGun
