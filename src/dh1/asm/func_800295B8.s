/* func_800295B8: Draw one textured quad face f (POLY_FT4, code 0x2C, length 9) at
 * D_800A30A4: transform it with RotTransPers4_nom, link it into the
 * ordering table D_800A32E4 at the largest SZ >> 3, copy the four uv/clut/
 * tpage words from D_800A3154 + f->tex and the colour word from D_800A2A34,
 * but only when func_800711DC returns more than 0.
 *
 * Hand-written: it relies on RotTransPers4_nom leaving the first screen
 * point in v1, which C can't express, and it uses $at
 * directly. Some work is dead: the clut byte at f + 0x12 and
 * t3 = t1 + 0x1C are overwritten before use, and the mult by 0x2C is never
 * read with mflo, so the texture offset f->tex is used unscaled. It also
 * writes 9 into the top byte of the ordering-table entry.
 */
glabel func_800295B8
    addiu      $sp, $sp, -0x18
    sw         $ra, 0x10($sp)
    addu       $t0, $a0, $zero
    lw         $a3, 0x0($a0)
    lw         $a2, 0x4($a0)
    lw         $a1, 0x8($a0)
    lw         $a0, 0xC($a0)
    jal        RotTransPers4_nom
     nop
    jal        func_800711DC
     nop
    slt        $at, $zero, $v0
    beqz       $at, .L800296E8
     lui       $a0, %hi(D_800A30A4)
    lw         $a0, %lo(D_800A30A4)($a0)
    mfc2       $t1, $12
    mfc2       $t2, $13
    mfc2       $t3, $14
    sw         $v1, 0x8($a0)
    sw         $t1, 0x10($a0)
    sw         $t2, 0x20($a0)
    sw         $t3, 0x18($a0)
    mfc2       $v0, $16
    mfc2       $t1, $17
    mfc2       $t2, $18
    mfc2       $t3, $19
    slt        $at, $v0, $t1
    beqz       $at, .L80029630
     ori       $t4, $zero, 0x9
    addu       $v0, $t1, $zero
  .L80029630:
    slt        $at, $v0, $t2
    beqz       $at, .L80029640
     ori       $t5, $zero, 0x2C
    addu       $v0, $t2, $zero
  .L80029640:
    slt        $at, $v0, $t3
    beqz       $at, .L80029650
     nop
    addu       $v0, $t3, $zero
  .L80029650:
    sra        $v0, $v0, 3
    lui        $v1, %hi(D_800A32E4)
    lw         $v1, %lo(D_800A32E4)($v1)
    sll        $v0, $v0, 2
    addu       $v0, $v0, $v1
    lh         $t3, 0x10($t0)
    lui        $t1, %hi(D_800A3154)
    lw         $t1, %lo(D_800A3154)($t1)
    ori        $t6, $zero, 0x2C
    mult       $t3, $t6
    lb         $t0, 0x12($t0)
    addu       $t1, $t1, $t3
    andi       $t0, $t0, 0x7F
    addu       $t3, $t1, $zero
    addiu      $t3, $t3, 0x1C
    lui        $t3, %hi(D_800A2A34)
    lw         $t3, %lo(D_800A2A34)($t3)
    sll        $t0, $t0, 1
    lw         $v1, 0x0($v0)
    nop
    sw         $a0, 0x0($v0)
    addu       $t0, $t3, $zero
    sw         $v1, 0x0($a0)
    sw         $t0, 0x4($a0)
    sb         $t4, 0x3($v0)
    sb         $t4, 0x3($a0)
    sb         $t5, 0x7($a0)
    lw         $t0, 0x0($t1)
    lw         $t4, 0x4($t1)
    lw         $t2, 0x8($t1)
    lw         $t3, 0xC($t1)
    sw         $t0, 0xC($a0)
    sw         $t4, 0x14($a0)
    sw         $t2, 0x1C($a0)
    sw         $t3, 0x24($a0)
    addiu      $a0, $a0, 0x28
    lui        $at, %hi(D_800A30A4)
    sw         $a0, %lo(D_800A30A4)($at)
  .L800296E8:
    lw         $ra, 0x10($sp)
    nop
    jr         $ra
     addiu     $sp, $sp, 0x18
endlabel func_800295B8
