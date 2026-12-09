/* GUN_OBJ_0: Set the flag D_800B5CF0 (acknowledge VBlank in GUN_OBJ_6E4) and return
 * its old value.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_0
    lui        $v1, %hi(D_800B5CF0)
    lw         $v1, %lo(D_800B5CF0)($v1)
    lui        $at, %hi(D_800B5CF0)
    sw         $a0, %lo(D_800B5CF0)($at)
    jr         $ra
     addu      $v0, $v1, $zero
endlabel GUN_OBJ_0
