/* NEWGUN_OBJ_188: Template, never called: _InitGun copies these four words (a call to
 * NEWGUN_OBJ_1CC) into the BIOS exception handler at +0x80.
 *
 * Hand-written: part of the light-gun assembly module with NEWGUN_OBJ_1CC.
 */
glabel NEWGUN_OBJ_188
    lui        $v0, %hi(NEWGUN_OBJ_1CC)
    addiu      $v0, $v0, %lo(NEWGUN_OBJ_1CC)
    jalr       $v0
     nop
endlabel NEWGUN_OBJ_188
