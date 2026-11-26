#ifndef OPTAB_H
#define OPTAB_H

/* DFD 모듈 P2_search_optab (Figure 8.11b)
 *   Parameters: Mnemonic opcode(I), Return code(O), Machine opcode(O)
 *   Called by : P2_assemble_inst
 * 반환값: 0 = 찾음(기계어는 *machine_opcode), -1 = 찾지 못함 */
int p2_search_optab(const char *mnemonic, int *machine_opcode);

#endif
