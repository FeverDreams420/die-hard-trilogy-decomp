/* read_gun_v: Return the line counts of the samples (D_800A2E0C).
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel read_gun_v
    lui        $v0, %hi(D_800A2E0C)
    jr         $ra
     addiu     $v0, $v0, %lo(D_800A2E0C)
endlabel read_gun_v
