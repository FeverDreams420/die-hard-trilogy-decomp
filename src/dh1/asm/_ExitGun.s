/* _ExitGun: Remove the light-gun hooks: replace the call at handler+0x80 with the nops
 * of NEWGUN_OBJ_19C, put back the exception vector saved in NEWGUN_OBJ_328
 * (clearing the copy), FlushCache, and leave the critical section.
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel _ExitGun
    lui        $at, %hi(D_800A2E74)
    sw         $ra, %lo(D_800A2E74)($at)
    jal        func_8006B3C0
     nop
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     addiu     $t1, $zero, 0x56
    lui        $t2, %hi(NEWGUN_OBJ_19C)
    lui        $t1, %hi(NEWGUN_OBJ_1A8)
    lw         $v0, 0x18($v0)
    addiu      $t2, $t2, %lo(NEWGUN_OBJ_19C)
    addiu      $t1, $t1, %lo(NEWGUN_OBJ_1A8)
  .L8001E1C8:
    lw         $v1, 0x0($t2)
    addiu      $t2, $t2, 0x4
    addiu      $v0, $v0, 0x4
    bne        $t2, $t1, .L8001E1C8
     sw        $v1, 0x7C($v0)
    lui        $v0, %hi(NEWGUN_OBJ_328)
    addiu      $v0, $v0, %lo(NEWGUN_OBJ_328)
    lw         $t2, 0x0($v0)
    nop
    beqz       $t2, .L8001E218
     nop
    addiu      $t2, $zero, 0x80
    addiu      $t1, $zero, 0x90
  .L8001E1FC:
    lw         $v1, 0x0($v0)
    addiu      $t2, $t2, 0x4
    sw         $v1, -0x4($t2)
    xor        $v1, $v1, $v1
    sw         $v1, 0x0($v0)
    bne        $t2, $t1, .L8001E1FC
     addiu     $v0, $v0, 0x4
  .L8001E218:
    jal        FlushCache
     nop
    jal        func_8006B3D0
     nop
    lui        $ra, %hi(D_800A2E74)
    lw         $ra, %lo(D_800A2E74)($ra)
    nop
    jr         $ra
     nop
endlabel _ExitGun
