// See LICENSE for license details.

#include "insn_template.h"
#include "insn_macros.h"

#define DECODE_MACRO_USAGE_LOGGED 0

// UVE_INSN_FLAG is substituted by the build (riscv.mk.in) with true for UVE
// instructions and false for all others. For UVE instructions the guard
// snapshots the streaming unit and rolls it back if the instruction traps,
// so that the re-executed instruction sees the stream state it started with.
#define PROLOGUE \
  uveReplayGuard_t<UVE_INSN_FLAG> uve_replay_guard(p->SU); \
  reg_t npc = sext_xlen(pc + INSN_LENGTH(OPCODE)); \
  if (p->ialign() == 32) assume(INSN_LENGTH(OPCODE) % 4 == 0)

#define EPILOGUE \
  trace_opcode(p, OPCODE, insn); \
  return npc

reg_t fast_rv32i_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 32
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

reg_t fast_rv64i_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 64
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

#undef DECODE_MACRO_USAGE_LOGGED
#define DECODE_MACRO_USAGE_LOGGED 1

reg_t logged_rv32i_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 32
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

reg_t logged_rv64i_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 64
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

#undef CHECK_REG
#define CHECK_REG(reg) require((reg) < 16)

#undef DECODE_MACRO_USAGE_LOGGED
#define DECODE_MACRO_USAGE_LOGGED 0

reg_t fast_rv32e_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 32
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

reg_t fast_rv64e_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 64
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

#undef DECODE_MACRO_USAGE_LOGGED
#define DECODE_MACRO_USAGE_LOGGED 1

reg_t logged_rv32e_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 32
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}

reg_t logged_rv64e_NAME(processor_t* p, insn_t insn, reg_t pc)
{
  #define xlen 64
  PROLOGUE;
  #include "insns/NAME.h"
  EPILOGUE;
  #undef xlen
}
