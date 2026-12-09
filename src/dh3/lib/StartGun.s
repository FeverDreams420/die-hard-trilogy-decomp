/* StartGun: Turn light-gun sampling on (D_800B5B7E).
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel StartGun
    addiu      $t6, $zero, 0x1
    lui        $at, %hi(D_800B5B7E)
    jr         $ra
     sb        $t6, %lo(D_800B5B7E)($at)
endlabel StartGun
