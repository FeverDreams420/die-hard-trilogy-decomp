/* _clear_gun_flag: Reset the number of samples taken (D_800A2E6C).
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel _clear_gun_flag
    lui        $at, %hi(D_800A2E6C)
    jr         $ra
     sw        $zero, %lo(D_800A2E6C)($at)
endlabel _clear_gun_flag
