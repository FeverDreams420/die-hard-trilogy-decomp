/* SelectGun: Choose the controller port that holds the gun (a0) and turn its
 * light-gun mode on or off (a1).
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel SelectGun
    lui        $v1, %hi(D_800B5ADC)
    addiu      $v1, $v1, %lo(D_800B5ADC)
    sll        $t6, $a0, 2
    addu       $v0, $v1, $t6
    lw         $t8, 0x0($v0)
    addiu      $t7, $zero, 0x1
    sb         $t7, 0x0($t8)
    lw         $t0, 0x0($v0)
    andi       $a1, $a1, 0xFF
    sll        $t9, $a1, 4
    beqz       $a1, .L8001DE68
     sb        $t9, 0x1($t0)
    not        $t1, $a0
    andi       $t2, $t1, 0x1
    sll        $t3, $t2, 2
    addu       $t4, $v1, $t3
    lw         $t5, 0x0($t4)
    lui        $at, %hi(D_800B5B7C)
    sb         $zero, 0x1($t5)
    sb         $a0, %lo(D_800B5B7C)($at)
  .L8001DE68:
    jr         $ra
     nop
endlabel SelectGun
