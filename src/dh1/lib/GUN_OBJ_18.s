/* GUN_OBJ_18: Reset the controller port (SIO0): mode, baud rate, then select each
 * port in turn with short delays.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_18
    addiu      $sp, $sp, -0x20
    sw         $s0, 0x18($sp)
    lui        $s0, %hi(D_8007C230)
    lw         $s0, %lo(D_8007C230)($s0)
    sw         $ra, 0x1C($sp)
    addiu      $t6, $zero, 0x40
    addiu      $t7, $zero, 0x88
    sh         $t6, 0xA($s0)
    addiu      $t8, $zero, 0xD
    sh         $t7, 0xE($s0)
    sh         $t8, 0x8($s0)
    addiu      $a0, $zero, 0xA
    jal        GUN_OBJ_8C
     sh        $zero, 0xA($s0)
    addiu      $t9, $zero, 0x2
    sh         $t9, 0xA($s0)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0xA
    addiu      $t0, $zero, 0x2002
    sh         $t0, 0xA($s0)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0xA
    sh         $zero, 0xA($s0)
    lw         $ra, 0x1C($sp)
    lui        $at, %hi(D_800A2CCC)
    lw         $s0, 0x18($sp)
    sw         $zero, %lo(D_800A2CCC)($at)
    jr         $ra
     addiu     $sp, $sp, 0x20
endlabel GUN_OBJ_18
