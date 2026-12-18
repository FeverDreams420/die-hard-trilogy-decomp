/* func_800296F8: Linear interpolation in 4.12 fixed point between a and b
 * by t (0x1000 = 1.0): returns (b * t + a * (0x1000 - t)) >> 12.
 *
 * Hand-written: GCC always puts a nop after an mflo unless a code label
 * follows it. There is no label here, yet the first mflo has no nop. A
 * padding nop also follows the function.
 */
glabel func_800296F8
    mult       $a2, $a1
    mflo       $v0
    ori        $v1, $zero, 0x1000
    subu       $v1, $v1, $a2
    mult       $a0, $v1
    mflo       $v1
    nop
    nop
    addu       $v0, $v0, $v1
    jr         $ra
     sra       $v0, $v0, 12
endlabel func_800296F8
    nop
