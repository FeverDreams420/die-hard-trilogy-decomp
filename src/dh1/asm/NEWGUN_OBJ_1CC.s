/* NEWGUN_OBJ_1CC: Light-gun interrupt handler. _InitGun patches a call to it
 * (NEWGUN_OBJ_188) into the BIOS exception handler at +0x80.
 *
 * When the mode D_800A2E70 isn't 1 it first needs bit 1 of 0x1F802030 and
 * writes 2 back. If IRQ 10 (0x400, lightpen) is pending and enabled, it
 * acknowledges it and stores sample D_800A2E6C: the dot count that
 * NEWGUN_OBJ_2FC latched at exception entry into D_800A2DAC, and the
 * timer 1 line count (read twice until stable) into D_800A2E0C. Once
 * D_800A2E78 samples are in it masks IRQ 10. Then it returns from the
 * exception itself: it restores v0, v1, at and ra from the interrupted
 * thread's TCB (via 0x108), jumps to its EPC and executes rfe. Otherwise it
 * branches to the empty func_8001E294, which returns to the BIOS handler.
 *
 * Hand-written: k0 is used throughout, and the exception return (TCB
 * restore, jr k0 with rfe in the delay slot) has no C equivalent.
 */
glabel NEWGUN_OBJ_1CC
    lui        $v0, %hi(D_800A2E70)
    lw         $v0, %lo(D_800A2E70)($v0)
    addiu      $at, $zero, 0x1
    beq        $v0, $at, .L8001E2CC
     lui       $v1, (0x1F801070 >> 16)
    lw         $v0, (0x1F802030 & 0xFFFF)($v1)
    nop
    andi       $v0, $v0, 0x2
    beqz       $v0, func_8001E294
     nop
    addiu      $v0, $zero, 0x2
    sw         $v0, (0x1F802030 & 0xFFFF)($v1)
  .L8001E2CC:
    lw         $v0, (0x1F801070 & 0xFFFF)($v1)
    nop
    andi       $v0, $v0, 0x400
    beqz       $v0, func_8001E294
     nop
    addiu      $v0, $zero, -0x401
    sw         $v0, (0x1F801070 & 0xFFFF)($v1)
    lw         $v0, (0x1F801074 & 0xFFFF)($v1)
    nop
    andi       $v0, $v0, 0x400
    beqz       $v0, func_8001E294
     nop
    lui        $k0, %hi(NEWGUN_OBJ_338)
    addiu      $k0, $k0, %lo(NEWGUN_OBJ_338)
    lw         $v0, 0x0($k0)
    nop
    lui        $k0, %hi(D_800A2E6C)
    lw         $k0, %lo(D_800A2E6C)($k0)
    lui        $at, %hi(D_800A2DAC)
    sll        $k0, $k0, 1
    addu       $at, $at, $k0
    sh         $v0, %lo(D_800A2DAC)($at)
  .L8001E324:
    lh         $v0, (0x1F801110 & 0xFFFF)($v1)
    lh         $at, (0x1F801110 & 0xFFFF)($v1)
    nop
    bne        $v0, $at, .L8001E324
     lui       $at, %hi(D_800A2E0C)
    addu       $at, $at, $k0
    sh         $v0, %lo(D_800A2E0C)($at)
    lui        $v0, %hi(D_800A2E6C)
    lw         $v0, %lo(D_800A2E6C)($v0)
    lui        $k0, %hi(D_800A2E78)
    lw         $k0, %lo(D_800A2E78)($k0)
    lui        $at, %hi(D_800A2E6C)
    addi       $v0, $v0, 0x1
    sw         $v0, %lo(D_800A2E6C)($at)
    slt        $at, $v0, $k0
    bnez       $at, .L8001E37C
     addiu     $v0, $zero, -0x401
    lw         $v0, (0x1F801074 & 0xFFFF)($v1)
    addiu      $at, $zero, -0x401
    and        $v0, $v0, $at
    sw         $v0, (0x1F801074 & 0xFFFF)($v1)
    addiu      $v0, $zero, -0x401
  .L8001E37C:
    j          .L8001E384
     sw        $v0, (0x1F801070 & 0xFFFF)($v1)
  .L8001E384:
    addiu      $k0, $zero, 0x100
    lw         $k0, 0x8($k0)
    nop
    lw         $k0, 0x0($k0)
    nop
    lw         $v0, 0x10($k0)
    lw         $v1, 0x14($k0)
    lw         $ra, 0x84($k0)
    addi       $k0, $k0, 0x8
    lw         $at, 0x4($k0)
    lw         $k0, 0x80($k0)
    nop
    jr         $k0
     rfe
endlabel NEWGUN_OBJ_1CC
