/* NEWGUN_OBJ_2FC: First code of every exception while the gun is on: latch timer 0's dot
 * count (0x1F801100) into NEWGUN_OBJ_338[0] as early as possible, keeping
 * v0 in NEWGUN_OBJ_338[1]. It then runs on into NEWGUN_OBJ_328, where
 * _InitGun saved the original four words of the exception vector.
 *
 * Hand-written: it uses only k0 and a saved v0, and falls through into the
 * next symbol. The addiu of %lo(D_1F800000) (0) is dead.
 */
glabel NEWGUN_OBJ_2FC
    lui        $k0, %hi(NEWGUN_OBJ_338)
    addiu      $k0, $k0, %lo(NEWGUN_OBJ_338)
    sw         $v0, 0x4($k0)
    lui        $k0, (0x1F801100 >> 16)
    lh         $v0, (0x1F801100 & 0xFFFF)($k0)
    addiu      $k0, $k0, %lo(D_1F800000)
    lui        $k0, %hi(NEWGUN_OBJ_338)
    addiu      $k0, $k0, %lo(NEWGUN_OBJ_338)
    sw         $v0, 0x0($k0)
    lw         $v0, 0x4($k0)
endlabel NEWGUN_OBJ_2FC
    nop
