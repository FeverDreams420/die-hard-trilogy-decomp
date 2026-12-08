/* InitGun: Set up the light gun: buffers for ports 0 and 1 (a0, a1) and the samples
 * wanted per frame (a2), the gun's send packets, the BIOS check, the hooks
 * (_InitGun) and timer 0.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel InitGun
    addiu      $sp, $sp, -0x20
    sw         $ra, 0x1C($sp)
    sw         $a0, 0x20($sp)
    sw         $a1, 0x24($sp)
    jal        func_8006B3C0
     sw        $a2, 0x28($sp)
    jal        StopGun
     nop
    jal        read_gun_h
     nop
    lui        $at, %hi(D_800A2D60)
    jal        read_gun_v
     sw        $v0, %lo(D_800A2D60)($at)
    lui        $v1, %hi(D_8007C234)
    lw         $v1, %lo(D_8007C234)($v1)
    lui        $at, %hi(D_800A2D5C)
    sw         $v0, %lo(D_800A2D5C)($at)
    lw         $t6, 0x4($v1)
    addiu      $a0, $zero, -0x401
    lw         $a1, 0x20($sp)
    lw         $a2, 0x24($sp)
    and        $t7, $t6, $a0
    sw         $t7, 0x4($v1)
    lw         $t8, 0x0($v1)
    lui        $at, %hi(D_800A321C)
    and        $t9, $t8, $a0
    sw         $t9, 0x0($v1)
    addiu      $t0, $a1, 0x2
    sw         $t0, %lo(D_800A321C)($at)
    lui        $at, %hi(D_800A3220)
    addiu      $t1, $a2, 0x2
    sw         $t1, %lo(D_800A3220)($at)
    lui        $at, %hi(D_800A2D6C)
    sw         $a1, %lo(D_800A2D6C)($at)
    sw         $a2, %lo(D_800A2D70)($at)
    lui        $at, %hi(D_800A2D74)
    addiu      $t2, $a1, 0x1
    addiu      $t3, $a2, 0x1
    sw         $t2, %lo(D_800A2D74)($at)
    jal        _clear_gun_flag
     sw        $t3, %lo(D_800A2D78)($at)
    lui        $at, %hi(D_800A2D64)
    sh         $zero, %lo(D_800A2D64)($at)
    lui        $at, %hi(D_800A2D66)
    sh         $zero, %lo(D_800A2D66)($at)
    lui        $at, %hi(D_800A2D7D)
    sb         $zero, %lo(D_800A2D7D)($at)
    lui        $at, %hi(D_800A2D7C)
    lui        $a0, %hi(D_800A2D84)
    lui        $a2, %hi(D_800A2D8A)
    sb         $zero, %lo(D_800A2D7C)($at)
    addiu      $a2, $a2, %lo(D_800A2D8A)
    addiu      $a0, $a0, %lo(D_800A2D84)
    addiu      $a1, $zero, 0x6
    jal        SendPAD
     addiu     $a3, $zero, 0x6
    jal        check_machine
     nop
    lui        $at, %hi(D_800A2D90)
    lw         $a1, 0x28($sp)
    sw         $v0, %lo(D_800A2D90)($at)
    jal        _InitGun
     addu      $a0, $v0, $zero
    jal        StartGun
     nop
    lui        $v0, %hi(D_8007C23C)
    lui        $t5, %hi(D_8007C240)
    lw         $v0, %lo(D_8007C23C)($v0)
    lw         $t5, %lo(D_8007C240)($t5)
    addiu      $t4, $zero, 0x3E8
    sw         $t4, 0x0($t5)
    addiu      $t6, $zero, 0x43
    sw         $zero, 0x0($v0)
    jal        func_8006B3D0
     sw        $t6, 0x0($v0)
    lw         $ra, 0x1C($sp)
    addiu      $sp, $sp, 0x20
    jr         $ra
     nop
endlabel InitGun
