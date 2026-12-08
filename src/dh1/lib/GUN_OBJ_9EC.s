/* GUN_OBJ_9EC: Fill in the interrupt record D_800A2CB4 (GUN_OBJ_6E4, GUN_OBJ_970).
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_9EC
    lui        $t6, %hi(GUN_OBJ_6E4)
    addiu      $t6, $t6, %lo(GUN_OBJ_6E4)
    lui        $at, %hi(D_800A2CB8)
    sw         $t6, %lo(D_800A2CB8)($at)
    lui        $t7, %hi(GUN_OBJ_970)
    addiu      $t7, $t7, %lo(GUN_OBJ_970)
    lui        $at, %hi(D_800A2CBC)
    sw         $t7, %lo(D_800A2CBC)($at)
    lui        $at, %hi(D_800A2CB4)
    sw         $zero, %lo(D_800A2CB4)($at)
    lui        $at, %hi(D_800A2CC0)
    jr         $ra
     sw        $zero, %lo(D_800A2CC0)($at)
endlabel GUN_OBJ_9EC
