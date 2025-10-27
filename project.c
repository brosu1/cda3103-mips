#include "spimcore.h"

// TODO: test/review every function here

/* ALU */
/* 10 Points */
void ALU(unsigned A,unsigned B,char ALUControl,unsigned *ALUresult,char *Zero)
{
    switch (ALUControl) {
    case 0b000:
        *ALUresult = A + B;
        break;
    case 0b001:
        *ALUresult = A - B;
        break;
    case 0b010:
        *ALUresult = ((int32_t)A < (int32_t)B) ? 1 : 0;
        break;
    case 0b011:
        *ALUresult = (A < B) ? 1 : 0;
        break;
    case 0b100:
        *ALUresult = A & B;
        break;
    case 0b101:
        *ALUresult = A | B;
        break;
    case 0b110:
        *ALUresult = B << 16;
        break;
    case 0b111:
        *ALUresult = ~A;
        break;
    default: // invalid ALUControl
        // XXX: undefined behavior
        break;
    }
    
    *Zero = (*ALUresult == 0) ? 1 : 0;
}

/* instruction fetch */
/* 10 Points */
int instruction_fetch(unsigned PC,unsigned *Mem,unsigned *instruction)
{
    // pc not word-aligned multiple of 4
    if (PC & 0b11) return 1; 

    // pc is too large
    if (PC > 0xFFFC) return 1; // last possible fetch is between 0xFFFC-0xFFFF
    
    // each index of memory is a 32-bit number
    *instruction = Mem[PC >> 2];
    return 0;
}


/* instruction partition */
/* 10 Points */
void instruction_partition(unsigned instruction, unsigned *op, unsigned *r1,unsigned *r2, unsigned *r3, unsigned *funct, unsigned *offset, unsigned *jsec)
{
    /* From spimcore.c
     * op, // instruction [31-26]
     * r1, // instruction [25-21]
     * r2, // instruction [20-16]
     * r3, // instruction [15-11]
     * funct, // instruction [5-0]
     * offset,// instruction [15-0]
     * jsec;  // instruction [25-0]
     */
    *op     = (instruction >> 26) & 0b111111;
    *r1     = (instruction >> 21) & 0b11111;
    *r2     = (instruction >> 16) & 0b11111;
    *r3     = (instruction >> 11) & 0b11111;
    *funct  =  instruction & 0b111111;
    *offset =  instruction & 0b1111111111111111;
    *jsec   =  instruction & 0b11111111111111111111111111;
}



/* instruction decode */
/* 15 Points */
int instruction_decode(unsigned op,struct_controls *controls)
{
    switch (op) {
    case 0x00: // R-type
        controls->RegDst   = 1;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b111; // use funct
        controls->MemWrite = 0;
        controls->ALUSrc   = 0;
        controls->RegWrite = 1;
        break;

    case 0x23: // lw
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 1;
        controls->MemtoReg = 1;
        controls->ALUOp    = 0b000; // add base+imm
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x2B: // sw
        controls->RegDst   = 2; // don't care
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 2; // don't care
        controls->ALUOp    = 0b000; // add base+imm
        controls->MemWrite = 1;
        controls->ALUSrc   = 1;
        controls->RegWrite = 0;
        break;

    case 0x04: // beq
        controls->RegDst   = 2; // don't care
        controls->Jump     = 0;
        controls->Branch   = 1;
        controls->MemRead  = 0;
        controls->MemtoReg = 2; // don't care
        controls->ALUOp    = 0b001; // subtract for compare
        controls->MemWrite = 0;
        controls->ALUSrc   = 0;
        controls->RegWrite = 0;
        break;

    case 0x02: // j
        controls->RegDst   = 2; // don't care
        controls->Jump     = 1;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 2; // don't care
        controls->ALUOp    = 0b000; // don't care
        controls->MemWrite = 0;
        controls->ALUSrc   = 2; // don't care
        controls->RegWrite = 0;
        break;

    case 0x08: // addi
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b000;
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x0A: // slti
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b010; // set less than (signed)
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x0B: // sltiu
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b011; // set less than (unsigned)
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x0C: // andi
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b100; // and
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x0D: // ori
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b101; // or
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    case 0x0F: // lui
        controls->RegDst   = 0;
        controls->Jump     = 0;
        controls->Branch   = 0;
        controls->MemRead  = 0;
        controls->MemtoReg = 0;
        controls->ALUOp    = 0b110; // shift left 16
        controls->MemWrite = 0;
        controls->ALUSrc   = 1;
        controls->RegWrite = 1;
        break;

    default:
        // Illegal / unsupported opcode
        return 1;
    }

    return 0;
}

/* Read Register */
/* 5 Points */
void read_register(unsigned r1,unsigned r2,unsigned *Reg,unsigned *data1,unsigned *data2)
{
    // hardwire 0 to 0 just in case
    *data1 = (r1 == 0) ? 0 : Reg[r1];
    *data2 = (r2 == 0) ? 0 : Reg[r2];
}


/* Sign Extend */
/* 10 Points */
void sign_extend(unsigned offset,unsigned *extended_value)
{
    // If the sign bit (bit 15) is 1, extend with 1s; otherwise extend with 0s
    if (offset & (0b1 << 15)) {
        // negative
        *extended_value = offset | 0xFFFF0000;
    } else {
        // positive
        *extended_value = offset & 0x0000FFFF;
    }
}

/* ALU operations */
/* 10 Points */
int ALU_operations(unsigned data1,unsigned data2,unsigned extended_value,unsigned funct,char ALUOp,char ALUSrc,unsigned *ALUresult,char *Zero)
{
    // Select second operand based on ALUSrc
    unsigned B = (ALUSrc == 0b1) ? extended_value : data2;

    char ALUControl;
    
    if (ALUOp == 0b111) { // R-type: derive from funct
        switch (funct) {
        case 0x20: // add
            ALUControl = 0b000; 
            break;
        case 0x22: // sub
            ALUControl = 0b001; 
            break;
        case 0x2A: // slt
            ALUControl = 0b010; 
            break;
        case 0x2B: // sltu
            ALUControl = 0b011; 
            break;
        case 0x24: // and
            ALUControl = 0b100; 
            break;
        case 0x25: // or
            ALUControl = 0b101; 
            break;
        default: // illegal/unsummported function
            return 1;
        }
    } else if (ALUOp >= 0b000 && ALUOp <= 0b110) {
        ALUControl = ALUOp;
    } else {
        return 1; // illegal/unsummported function
    }

    ALU(data1, B, ALUControl, ALUresult, Zero);

    return 0;
}

/* Read / Write Memory */
/* 10 Points */
int rw_memory(unsigned ALUresult,unsigned data2,char MemWrite,char MemRead,unsigned *memdata,unsigned *Mem)
{
    // neighter operation, do nothing
    if (MemRead == 0 && MemWrite == 0)
        return 0;
    // both operation
    if (MemRead == 1 && MemWrite == 1)
        return 1;
    // unaligned address
    if (ALUresult & 0b11)
        return 1;
    // out-of-range address
    if (ALUresult > 0xFFFC) // last possible is 0xFFFC-0xFFFF
        return 1;

    // lw
    if (MemRead == 1 && MemWrite == 0) {
        *memdata = Mem[ALUresult >> 2];
        return 0;
    }
    
    // sw
    if (MemWrite == 1 && MemRead == 0) {
        Mem[ALUresult >> 2] = data2;
        return 0;
    }
    
    // not sure how somebody would get here
    return 1;
}


/* Write Register */
/* 10 Points */
void write_register(unsigned r2,unsigned r3,unsigned memdata,unsigned ALUresult,char RegWrite,char RegDst,char MemtoReg,unsigned *Reg)
{
    // uhhh why?
    if (RegWrite != 0b1)
        return;

    unsigned dest = (RegDst == 0b1) ? r3 : r2;
    unsigned value = (MemtoReg == 0b1) ? memdata : ALUresult;

    // $zero hardwired, don't write
    if (dest == 0)
        return;

    Reg[dest] = value;
}

/* PC update */
/* 10 Points */
void PC_update(unsigned jsec,unsigned extended_value,char Branch,char Jump,char Zero,unsigned *PC)
{
    unsigned next = *PC + 4;

    // Taken branch
    if (Branch == 0b1 && Zero == 0b1)
        next += (extended_value << 2);

    // Jump
    if (Jump == 0b1)
        next = (next & (0b1111 << 28)) | (jsec << 2);

    *PC = next;
}
