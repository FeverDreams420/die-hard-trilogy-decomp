/* GUN_OBJ_9EC: Fill in the interrupt record D_800B6810 (GUN_OBJ_6E4, GUN_OBJ_970).
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_9EC
    lui        $t6, %hi(GUN_OBJ_6E4)
    addiu      $t6, $t6, %lo(GUN_OBJ_6E4)
    lui        $at, %hi(D_800B6814)
    sw         $t6, %lo(D_800B6814)($at)
    lui        $t7, %hi(GUN_OBJ_970)
    addiu      $t7, $t7, %lo(GUN_OBJ_970)
    lui        $at, %hi(D_800B6818)
    sw         $t7, %lo(D_800B6818)($at)
    lui        $at, %hi(D_800B6810)
    sw         $zero, %lo(D_800B6810)($at)
    lui        $at, %hi(D_800B681C)
    jr         $ra
     sw        $zero, %lo(D_800B681C)($at)
endlabel GUN_OBJ_9EC
