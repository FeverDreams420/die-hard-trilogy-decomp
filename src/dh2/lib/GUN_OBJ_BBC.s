/* GUN_OBJ_BBC: Turn controller reading off (D_800B6820).
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel GUN_OBJ_BBC
    lui        $at, %hi(D_800B6820)
    jr         $ra
     sw        $zero, %lo(D_800B6820)($at)
endlabel GUN_OBJ_BBC
    nop
    nop
