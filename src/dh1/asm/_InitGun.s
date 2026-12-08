/* _InitGun: Install the light-gun hooks: save the mode (a0) in D_800A2E70 and the
 * samples wanted (a1) in D_800A2E78, enter a critical section, find the BIOS
 * exception handler through B(56h) GetC0Table, and copy the call template
 * NEWGUN_OBJ_188 to its +0x80. The first time, it saves the four words at the
 * exception vector 0x80 in NEWGUN_OBJ_328 and puts NEWGUN_OBJ_2EC there.
 * Then FlushCache. It keeps ra in D_800A2E74 instead of a stack frame and
 * leaves the critical section to the caller.
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel _InitGun
    lui        $at, %hi(D_800A2E74)
    sw         $ra, %lo(D_800A2E74)($at)
    lui        $at, %hi(D_800A2E70)
    sw         $a0, %lo(D_800A2E70)($at)
    lui        $at, %hi(D_800A2E78)
    jal        func_8006B3C0
     sw        $a1, %lo(D_800A2E78)($at)
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     addiu     $t1, $zero, 0x56
    lui        $t2, %hi(NEWGUN_OBJ_188)
    lui        $t1, %hi(NEWGUN_OBJ_198)
    lw         $v0, 0x18($v0)
    addiu      $t2, $t2, %lo(NEWGUN_OBJ_188)
    addiu      $t1, $t1, %lo(NEWGUN_OBJ_198)
  .L8001E10C:
    lw         $v1, 0x0($t2)
    addiu      $t2, $t2, 0x4
    addiu      $v0, $v0, 0x4
    bne        $t2, $t1, .L8001E10C
     sw        $v1, 0x7C($v0)
    lui        $v0, %hi(NEWGUN_OBJ_328)
    addiu      $v0, $v0, %lo(NEWGUN_OBJ_328)
    lw         $t2, 0x0($v0)
    nop
    bnez       $t2, .L8001E17C
     nop
    addiu      $t2, $zero, 0x80
    addiu      $t1, $zero, 0x90
  .L8001E140:
    lw         $v1, 0x0($t2)
    addiu      $t2, $t2, 0x4
    addiu      $v0, $v0, 0x4
    bne        $t2, $t1, .L8001E140
     sw        $v1, -0x4($v0)
    lui        $t2, %hi(NEWGUN_OBJ_2EC)
    lui        $t1, %hi(NEWGUN_OBJ_2FC)
    addiu      $v0, $zero, 0x80
    addiu      $t2, $t2, %lo(NEWGUN_OBJ_2EC)
    addiu      $t1, $t1, %lo(NEWGUN_OBJ_2FC)
  .L8001E168:
    lw         $v1, 0x0($t2)
    addiu      $t2, $t2, 0x4
    addiu      $v0, $v0, 0x4
    bne        $t2, $t1, .L8001E168
     sw        $v1, -0x4($v0)
  .L8001E17C:
    jal        FlushCache
     nop
    lui        $ra, %hi(D_800A2E74)
    lw         $ra, %lo(D_800A2E74)($ra)
    nop
    jr         $ra
     nop
endlabel _InitGun
