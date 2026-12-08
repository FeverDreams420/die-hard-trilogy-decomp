/* NEWGUN_OBJ_2EC: Exception-vector stub. _InitGun copies these four words to 0x80000080
 * so that every exception jumps to NEWGUN_OBJ_2FC.
 *
 * Hand-written: it is copied rather than called, and it can only use k0.
 */
glabel NEWGUN_OBJ_2EC
    lui        $k0, %hi(NEWGUN_OBJ_2FC)
    addiu      $k0, $k0, %lo(NEWGUN_OBJ_2FC)
    jr         $k0
     nop
endlabel NEWGUN_OBJ_2EC
