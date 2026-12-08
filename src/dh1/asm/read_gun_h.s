/* read_gun_h: Return the dot counts of the samples (D_800A2DAC).
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel read_gun_h
    lui        $v0, %hi(D_800A2DAC)
    jr         $ra
     addiu     $v0, $v0, %lo(D_800A2DAC)
endlabel read_gun_h
