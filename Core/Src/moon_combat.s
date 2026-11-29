.syntax unified
.cpu cortex-m4
.thumb
.text
.align 2
.global moon_damage_asm
.type moon_damage_asm, %function
/* int moon_damage_asm(int attack, int defense, int hard_bonus)
 * ARM ABI: r0=attack, r1=defense, r2=hard_bonus, result in r0.
 * Returns max(1, attack - defense + (hard_bonus ? 2 : 0)).
 */
.thumb_func
moon_damage_asm:
    subs r0, r0, r1
    cmp  r2, #0
    beq  1f
    adds r0, r0, #2
1:
    cmp  r0, #1
    bge  2f
    movs r0, #1
2:
    bx lr
.size moon_damage_asm, .-moon_damage_asm
