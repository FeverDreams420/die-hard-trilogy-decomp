/* SendPAD: Set the send buffers and sizes for ports 0 and 1.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel SendPAD
    lui        $at, %hi(D_800B6838)
    sw         $a0, %lo(D_800B6838)($at)
    sw         $a2, %lo(D_800B683C)($at)
    lui        $at, %hi(D_800B6848)
    sw         $a1, %lo(D_800B6848)($at)
    sw         $a3, %lo(D_800B684C)($at)
    jr         $ra
     addiu     $v0, $zero, 0x1
endlabel SendPAD
