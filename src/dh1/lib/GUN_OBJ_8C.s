/* GUN_OBJ_8C: Busy-wait: count the argument down to zero through its stack slot.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_8C
    sw         $a0, 0x0($sp)
    lw         $v0, 0x0($sp)
    lw         $t6, 0x0($sp)
    nop
    addiu      $t7, $t6, -0x1
    beqz       $v0, .L8001D5C0
     sw        $t7, 0x0($sp)
  .L8001D5A8:
    lw         $v0, 0x0($sp)
    lw         $t8, 0x0($sp)
    nop
    addiu      $t9, $t8, -0x1
    bnez       $v0, .L8001D5A8
     sw        $t9, 0x0($sp)
  .L8001D5C0:
    jr         $ra
     nop
endlabel GUN_OBJ_8C
