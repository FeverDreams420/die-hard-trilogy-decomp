/* SendPAD: Set the send buffers and sizes for ports 0 and 1.
 *
 * Built with another compiler, not GCC: temporaries start at $t6, arguments
 * go to the caller's home slots, and branch delay slots are filled by copying
 * the target's first instruction.
 */
glabel SendPAD
    lui        $at, %hi(D_800A2CDC)
    sw         $a0, %lo(D_800A2CDC)($at)
    sw         $a2, %lo(D_800A2CE0)($at)
    lui        $at, %hi(D_800A2CEC)
    sw         $a1, %lo(D_800A2CEC)($at)
    sw         $a3, %lo(D_800A2CF0)($at)
    jr         $ra
     addiu     $v0, $zero, 0x1
endlabel SendPAD
