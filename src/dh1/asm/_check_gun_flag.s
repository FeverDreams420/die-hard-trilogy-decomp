/* _check_gun_flag: Return the number of samples taken (D_800A2E6C).
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel _check_gun_flag
    lui        $v0, %hi(D_800A2E6C)
    lw         $v0, %lo(D_800A2E6C)($v0)
    jr         $ra
     nop
endlabel _check_gun_flag
