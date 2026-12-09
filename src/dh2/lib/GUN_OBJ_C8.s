/* GUN_OBJ_C8: Exchange one packet with the controller in port a0: send 0x01, 0x42,
 * 0x00 and then the bytes from SendPAD's buffer (masked to 0 if that
 * buffer is empty), storing the replies in InitPAD's buffer. Byte 0 of that
 * buffer is 0 on success and 0xFF on failure (no acknowledge in time, or
 * no 0x5A). Returns 0 or 0xFFFF.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_C8
    addiu      $sp, $sp, -0x70
    sw         $ra, 0x3C($sp)
    sw         $s6, 0x38($sp)
    sw         $s4, 0x30($sp)
    sw         $s5, 0x34($sp)
    lui        $t7, %hi(D_800B6830)
    sw         $s2, 0x28($sp)
    addiu      $t7, $t7, %lo(D_800B6830)
    sll        $t6, $a0, 2
    sw         $s3, 0x2C($sp)
    sw         $s0, 0x20($sp)
    sw         $s1, 0x24($sp)
    sw         $zero, 0x50($sp)
    addu       $v0, $t6, $t7
    lw         $t9, 0x0($v0)
    addiu      $t8, $zero, 0xFF
    addu       $s6, $zero, $zero
    bnez       $a0, .L8001D61C
     sb        $t8, 0x0($t9)
    b          .L8001D620
     addu      $s0, $zero, $zero
  .L8001D61C:
    addiu      $s0, $zero, 0x2000
  .L8001D620:
    lui        $s1, %hi(D_80089530)
    lw         $s1, %lo(D_80089530)($s1)
    lui        $t2, %hi(D_800B6838)
    ori        $t0, $s0, 0x2
    addiu      $t2, $t2, %lo(D_800B6838)
    sll        $t1, $a0, 2
    addu       $v1, $t1, $t2
    sh         $t0, 0xA($s1)
    lw         $s2, 0x0($v1)
    lw         $s3, 0x0($v0)
    lb         $t3, 0x0($s2)
    addiu      $s3, $s3, 0x1
    beqz       $t3, .L8001D664
     nop
    beqz       $s2, .L8001D664
     nop
    addiu      $s6, $zero, -0x1
  .L8001D664:
    lbu        $zero, 0x0($s1)
    sw         $v1, 0x44($sp)
    addiu      $s2, $s2, 0x1
    sw         $v0, 0x48($sp)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0x28
    ori        $t4, $s0, 0x1003
    sh         $t4, 0xA($s1)
    lui        $at, %hi(D_800B6808)
    sw         $s0, %lo(D_800B6808)($at)
    lhu        $t5, 0x4($s1)
    nop
    andi       $t6, $t5, 0x1
    bnez       $t6, .L8001D6B8
     addiu     $t9, $zero, 0x1
  .L8001D6A0:
    lhu        $t7, 0x4($s1)
    nop
    andi       $t8, $t7, 0x1
    beqz       $t8, .L8001D6A0
     nop
    addiu      $t9, $zero, 0x1
  .L8001D6B8:
    sb         $t9, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0x14
    lhu        $t0, 0xA($s1)
    lui        $s0, %hi(D_80089534)
    lw         $s0, %lo(D_80089534)($s0)
    ori        $t1, $t0, 0x10
    addiu      $s5, $zero, -0x81
    sh         $t1, 0xA($s1)
    sw         $s5, 0x0($s0)
    sw         $zero, 0x50($sp)
    lhu        $t2, 0x4($s1)
    nop
    andi       $t3, $t2, 0x2
    bnez       $t3, .L8001D70C
     nop
  .L8001D6F8:
    lhu        $t4, 0x4($s1)
    nop
    andi       $t5, $t4, 0x2
    beqz       $t5, .L8001D6F8
     nop
  .L8001D70C:
    lbu        $zero, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0x28
    lw         $t6, 0x0($s0)
    nop
    andi       $t7, $t6, 0x80
    bnez       $t7, .L8001D760
     addiu     $t2, $zero, 0x42
    lw         $v0, 0x50($sp)
  .L8001D730:
    lw         $t8, 0x50($sp)
    slti       $v0, $v0, 0x51
    xori       $v0, $v0, 0x1
    addiu      $t9, $t8, 0x1
    bnez       $v0, .L8001DA60
     sw        $t9, 0x50($sp)
    lw         $t0, 0x0($s0)
    nop
    andi       $t1, $t0, 0x80
    beqz       $t1, .L8001D730
     lw        $v0, 0x50($sp)
    addiu      $t2, $zero, 0x42
  .L8001D760:
    sb         $t2, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0x19
    lhu        $t3, 0xA($s1)
    nop
    ori        $t4, $t3, 0x10
    sh         $t4, 0xA($s1)
    sw         $s5, 0x0($s0)
    sw         $zero, 0x50($sp)
    lhu        $t5, 0x4($s1)
    nop
    andi       $t6, $t5, 0x2
    bnez       $t6, .L8001D7AC
     nop
  .L8001D798:
    lhu        $t7, 0x4($s1)
    nop
    andi       $t8, $t7, 0x2
    beqz       $t8, .L8001D798
     nop
  .L8001D7AC:
    lbu        $v0, 0x0($s1)
    addiu      $s3, $s3, 0x1
    sll        $v0, $v0, 24
    sra        $v0, $v0, 24
    andi       $v1, $v0, 0xF
    sll        $t9, $v1, 24
    sll        $s4, $v1, 24
    sra        $t0, $t9, 24
    sb         $v0, -0x1($s3)
    bnez       $t0, .L8001D7DC
     sra       $s4, $s4, 24
    addiu      $s4, $zero, 0x10
  .L8001D7DC:
    lw         $t1, 0x0($s0)
    nop
    andi       $t2, $t1, 0x80
    bnez       $t2, .L8001D820
     nop
    lw         $v0, 0x50($sp)
  .L8001D7F4:
    lw         $t3, 0x50($sp)
    slti       $v0, $v0, 0x51
    xori       $v0, $v0, 0x1
    addiu      $t4, $t3, 0x1
    bnez       $v0, .L8001DA60
     sw        $t4, 0x50($sp)
    lw         $t5, 0x0($s0)
    nop
    andi       $t6, $t5, 0x80
    beqz       $t6, .L8001D7F4
     lw        $v0, 0x50($sp)
  .L8001D820:
    sb         $zero, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0x14
    lhu        $t7, 0xA($s1)
    nop
    ori        $t8, $t7, 0x10
    sh         $t8, 0xA($s1)
    sw         $s5, 0x0($s0)
    sw         $zero, 0x50($sp)
    lhu        $t9, 0x4($s1)
    nop
    andi       $t0, $t9, 0x2
    bnez       $t0, .L8001D86C
     nop
  .L8001D858:
    lhu        $t1, 0x4($s1)
    nop
    andi       $t2, $t1, 0x2
    beqz       $t2, .L8001D858
     nop
  .L8001D86C:
    lbu        $v0, 0x0($s1)
    addiu      $at, $zero, 0x5A
    sll        $v0, $v0, 24
    sra        $v0, $v0, 24
    bne        $v0, $at, .L8001DA64
     lw        $t0, 0x48($sp)
    blez       $s4, .L8001DA48
     lw        $t7, 0x48($sp)
  .L8001D88C:
    lw         $t3, 0x0($s0)
    nop
    andi       $t4, $t3, 0x80
    bnez       $t4, .L8001D8D0
     nop
    lw         $v0, 0x50($sp)
  .L8001D8A4:
    lw         $t5, 0x50($sp)
    slti       $v0, $v0, 0x51
    xori       $v0, $v0, 0x1
    addiu      $t6, $t5, 0x1
    bnez       $v0, .L8001DA60
     sw        $t6, 0x50($sp)
    lw         $t7, 0x0($s0)
    nop
    andi       $t8, $t7, 0x80
    beqz       $t8, .L8001D8A4
     lw        $v0, 0x50($sp)
  .L8001D8D0:
    lb         $t9, 0x0($s2)
    addiu      $s2, $s2, 0x1
    and        $t0, $t9, $s6
    sb         $t0, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0xA
    lhu        $t1, 0xA($s1)
    nop
    ori        $t2, $t1, 0x10
    sh         $t2, 0xA($s1)
    sw         $s5, 0x0($s0)
    sw         $zero, 0x50($sp)
    lhu        $t3, 0x4($s1)
    nop
    andi       $t4, $t3, 0x2
    bnez       $t4, .L8001D970
     nop
  .L8001D914:
    lw         $t5, 0x0($s0)
    nop
    andi       $t6, $t5, 0x80
    beqz       $t6, .L8001D95C
     nop
    lhu        $t7, 0x4($s1)
    nop
    andi       $t8, $t7, 0x2
    bnez       $t8, .L8001D950
     nop
  .L8001D93C:
    lhu        $t9, 0x4($s1)
    nop
    andi       $t0, $t9, 0x2
    beqz       $t0, .L8001D93C
     nop
  .L8001D950:
    lbu        $zero, 0x0($s1)
    b          .L8001DA64
     lw        $t0, 0x48($sp)
  .L8001D95C:
    lhu        $t1, 0x4($s1)
    nop
    andi       $t2, $t1, 0x2
    beqz       $t2, .L8001D914
     nop
  .L8001D970:
    lbu        $v0, 0x0($s1)
    addiu      $s3, $s3, 0x1
    sll        $v0, $v0, 24
    sra        $v0, $v0, 24
    sb         $v0, -0x1($s3)
    lw         $t3, 0x0($s0)
    nop
    andi       $t4, $t3, 0x80
    bnez       $t4, .L8001D9C8
     nop
    lw         $v0, 0x50($sp)
  .L8001D99C:
    lw         $t5, 0x50($sp)
    slti       $v0, $v0, 0x51
    xori       $v0, $v0, 0x1
    addiu      $t6, $t5, 0x1
    bnez       $v0, .L8001DA60
     sw        $t6, 0x50($sp)
    lw         $t7, 0x0($s0)
    nop
    andi       $t8, $t7, 0x80
    beqz       $t8, .L8001D99C
     lw        $v0, 0x50($sp)
  .L8001D9C8:
    lb         $t9, 0x0($s2)
    addiu      $s2, $s2, 0x1
    and        $t0, $t9, $s6
    sb         $t0, 0x0($s1)
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0xA
    lhu        $t1, 0xA($s1)
    nop
    ori        $t2, $t1, 0x10
    sh         $t2, 0xA($s1)
    sw         $s5, 0x0($s0)
    sw         $zero, 0x50($sp)
    lhu        $t3, 0x4($s1)
    nop
    andi       $t4, $t3, 0x2
    bnez       $t4, .L8001DA20
     nop
  .L8001DA0C:
    lhu        $t5, 0x4($s1)
    nop
    andi       $t6, $t5, 0x2
    beqz       $t6, .L8001DA0C
     nop
  .L8001DA20:
    lbu        $v0, 0x0($s1)
    addiu      $s4, $s4, -0x1
    sll        $s4, $s4, 24
    sll        $v0, $v0, 24
    sra        $v0, $v0, 24
    sra        $s4, $s4, 24
    sb         $v0, 0x0($s3)
    bgtz       $s4, .L8001D88C
     addiu     $s3, $s3, 0x1
    lw         $t7, 0x48($sp)
  .L8001DA48:
    addu       $v0, $zero, $zero
    lw         $t8, 0x0($t7)
    nop
    sb         $zero, 0x0($t8)
    b          .L8001DAA8
     sh        $zero, 0xA($s1)
  .L8001DA60:
    lw         $t0, 0x48($sp)
  .L8001DA64:
    addiu      $t9, $zero, 0xFF
    lw         $t1, 0x0($t0)
    lui        $t3, %hi(D_800B6838)
    sb         $t9, 0x0($t1)
    lw         $t2, 0x44($sp)
    addiu      $t3, $t3, %lo(D_800B6838)
    beq        $t2, $t3, .L8001DA94
     addiu     $t5, $zero, 0x2002
    addiu      $t4, $zero, 0x2
    b          .L8001DA98
     sh        $t4, 0xA($s1)
    addiu      $t5, $zero, 0x2002
  .L8001DA94:
    sh         $t5, 0xA($s1)
  .L8001DA98:
    jal        GUN_OBJ_8C
     addiu     $a0, $zero, 0xA
    sh         $zero, 0xA($s1)
    ori        $v0, $zero, 0xFFFF
  .L8001DAA8:
    lw         $ra, 0x3C($sp)
    lw         $s0, 0x20($sp)
    lw         $s1, 0x24($sp)
    lw         $s2, 0x28($sp)
    lw         $s3, 0x2C($sp)
    lw         $s4, 0x30($sp)
    lw         $s5, 0x34($sp)
    lw         $s6, 0x38($sp)
    jr         $ra
     addiu     $sp, $sp, 0x70
endlabel GUN_OBJ_C8
