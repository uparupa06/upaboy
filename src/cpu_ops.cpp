#include "cpu.hpp"

void CPU::set_16_bit_half_carry_addition(uint16_t a, uint16_t b) {
	if ((int)( (a & 0xFFF) + (b & 0xFFF) ) > 0xFFF) {
		set_flag(HALF_CARRY_FLAG);
	} else {
		unset_flag(HALF_CARRY_FLAG);
	}
}

void CPU::set_16_bit_carry_addition(uint16_t a, uint16_t b) {
	if ((int)(a + b) > 0xFFFF) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
}
				
void CPU::rlca() {
	uint8_t bit7 = A >> 7;
	A = A << 1;
	A = A | bit7;
	if (bit7 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	unset_flag(ZERO_FLAG);
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
}

void CPU::rrca() {
	uint8_t bit0 = A & 0b1;
	A = A >> 1;
	A = A | (bit0 << 7);
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	unset_flag(ZERO_FLAG);
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
}

void CPU::rla() {
	uint8_t bit7 = A >> 7;
	uint8_t prev_carry = get_flag(CARRY_FLAG);
	A = A << 1;
	A = A | prev_carry;
	if (bit7 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	unset_flag(ZERO_FLAG);
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
} 

void CPU::rra() {
	uint8_t bit0 = A & 0b1;
	uint8_t prev_carry = get_flag(CARRY_FLAG);
	A = (A >> 1) & 0x7F;
	A = A | (prev_carry << 7);
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	unset_flag(ZERO_FLAG);
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
}

void CPU::daa() {
	uint8_t adjustment = 0;
	if (get_flag(SUBTRACTION_FLAG) == 1) {
		if (get_flag(HALF_CARRY_FLAG) == 1) {
			adjustment += 0x6;
		}
		if (get_flag(CARRY_FLAG) == 1) {
			adjustment += 0x60;
		}
		A -= adjustment;
	} else {
		if (get_flag(HALF_CARRY_FLAG) == 1 || ( (A & 0xF) > 0x9)) {
			adjustment += 0x6;
		}
		if (get_flag(CARRY_FLAG) == 1 || A > 0x99) {
			adjustment += 0x60;
			set_flag(CARRY_FLAG);
		}
		A += adjustment;
	}
	if (A == 0) {
		set_flag(ZERO_FLAG);
	} else {
		unset_flag(ZERO_FLAG);
	}
	unset_flag(HALF_CARRY_FLAG);
}

void CPU::cpl() {
	set_flag(SUBTRACTION_FLAG);
	set_flag(HALF_CARRY_FLAG);
	A = ~A;
}

void CPU::scf() {
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
	set_flag(CARRY_FLAG);
}

void CPU::ccf() {
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
	if (get_flag(CARRY_FLAG) == 1) {
		unset_flag(CARRY_FLAG);
	} else {
		set_flag(CARRY_FLAG);
	}
}

void CPU::execute_0_ops(Opcode& opcode) {
	uint8_t* ptr = &A;
	uint8_t e8 = 0;
	uint16_t n16 = 0;
	switch (opcode.r) {
		case 0:
			switch (opcode.m) {
				case 0: opcode.sz = 1; opcode.tcyc = 4; break; // NOP
				case 1: // LD [a16],SP
					n16 = (PC2() << 8) + PC1();
					bus.set(n16, getSP() & 0xFF );
					bus.set(n16 + 1, getSP() >> 8);
					opcode.tcyc = 20;
					opcode.sz = 3;
					break;
				case 2:
					opcode.tcyc = 4;
					opcode.sz = 2;
					bus.set(KEY1, bus.fetch(KEY1, false) | 0x80, false);
					bus.m_tick();
					bus.double_speed = !(bus.double_speed);
					break;
				case 3: opcode.tcyc = 12; opcode.sz = 2; PC = PC + convert_e8_to_decimal(PC1()); bus.m_tick(); break;
				case 4:
					opcode.tcyc = 8; opcode.sz = 2;
					e8 = PC1();
					if (get_flag(ZERO_FLAG) == 0) {
						opcode.sz = 0;
						opcode.tcyc = 12;
						PC = PC + 2 + convert_e8_to_decimal(e8);
						bus.m_tick();
					}
					break;
				case 5:
					opcode.tcyc = 8; opcode.sz = 2;
					e8 = PC1();
					if (get_flag(ZERO_FLAG) == 1) {
						opcode.sz = 0;
						opcode.tcyc = 12;
						PC = PC + 2 + convert_e8_to_decimal(e8);
						bus.m_tick();
					}
					break;
				case 6:
					opcode.tcyc = 8; opcode.sz = 2;
					e8 = PC1();
					if (get_flag(CARRY_FLAG) == 0) {
						opcode.sz = 0;
						opcode.tcyc = 12;
						PC = PC + 2 + convert_e8_to_decimal(e8);
						bus.m_tick();
					}
					break;
				case 7:
					opcode.tcyc = 8; opcode.sz = 2;
					e8 = PC1();
					if (get_flag(CARRY_FLAG) == 1) {
						opcode.sz = 0;
						opcode.tcyc = 12;
						PC = PC + 2 + convert_e8_to_decimal(e8);
						bus.m_tick();
					}
					break;
				default: break;
			}
			break;
		case 1:
			if (opcode.m % 2 == 0) {
				opcode.sz = 3;
				opcode.tcyc = 12;
				switch (opcode.m) {
					case 0:  setBC((uint16_t)((PC2() << 8) + PC1())); break; // LD BC,n16
					case 2:  setDE((uint16_t)((PC2() << 8) + PC1())); break; // LD DE,n16
					case 4:  setHL((uint16_t)((PC2() << 8) + PC1())); break; // LD HL,n16
					case 6:  setSP((uint16_t)((PC2() << 8) + PC1())); break; // LD SP,n16
					default: break;
				}
			} else {
				opcode.sz = 1;
				opcode.tcyc = 8;
				
				uint16_t r16 = 0;
				switch(opcode.m) {
				case 1: r16 = getBC(); bus.m_tick(); break; // ADD HL,BC
				case 3: r16 = getDE(); bus.m_tick();  break; // ADD HL,DE
				case 5: r16 = getHL(); bus.m_tick();  break; // ADD HL,HL
				case 7: r16 = getSP(); bus.m_tick();  break; // ADD HL,SP
				default: break;
				}

				set_16_bit_half_carry_addition(getHL(), r16);
				set_16_bit_carry_addition(getHL(), r16);
				unset_flag(SUBTRACTION_FLAG);
				setHL((uint16_t)(getHL() + r16));
				
			}
			break;
		case 2:
			opcode.tcyc = 8;
			switch(opcode.m) {
				case 0:  bus.set(getBC(), A)    ; break; // LD [BC],A
				case 2:  bus.set(getDE(), A)    ; break; // LD [DE],A
				case 1:  A = bus.fetch(getBC()) ; break; // LD A,[BC]
				case 3:  A = bus.fetch(getDE()) ; break; // LD A,[DE]

				case 4:  bus.set(getHL(), A)    ; setHL(getHL() + 1); break; // LD [HL+],A
				case 6:  bus.set(getHL(), A)    ; setHL(getHL() - 1); break; // LD [HL-],A
				case 5:  A = bus.fetch(getHL()) ; setHL(getHL() + 1); break; // LD A,[HL+]
				case 7:  A = bus.fetch(getHL()) ; setHL(getHL() - 1); break; // LD A,[HL-]
				default:                                              break; 
			}
			break;
		case 3:
			opcode.tcyc = 8;
			switch(opcode.m) {
				case 0:  setBC(getBC() + 1); break; // INC BC
				case 1:  setBC(getBC() - 1); break; // DEC BC
				case 2:  setDE(getDE() + 1); break; // INC DE
				case 3:  setDE(getDE() - 1); break; // DEC DE
				case 4:  setHL(getHL() + 1); break; // INC HL
				case 5:  setHL(getHL() - 1); break; // DEC HL
				case 6:  setSP(getSP() + 1); break; // INC SP
				case 7:  setSP(getSP() - 1); break; // DEC SP
				default:                     break;
			}
			bus.m_tick();
			break;
		case 4:
		case 5:
			if (opcode.m == 6) {
				opcode.tcyc = 12;
				uint8_t r8 = bus.fetch(getHL());
				if (opcode.r == 4) {
					unset_flag(SUBTRACTION_FLAG);
					set_half_carry_addition(r8, 1);
					r8 = r8 + 1;
					bus.set(getHL(), r8); // INC [HL]
				} else {
					set_flag(SUBTRACTION_FLAG);
					set_half_carry_subtraction(r8, 1);
					r8 = r8 - 1;
					bus.set(getHL(), r8); // DEC [HL]
				}
				if (r8 == 0) {
					set_flag(ZERO_FLAG);
				} else {
					unset_flag(ZERO_FLAG);
				}
			} else {
				ptr = &A; // Pointer was used as referent of reference cannot be changed after initialisation
				switch (opcode.m) {
					case 0:  ptr = &B; break; // INC B DEC B
					case 1:  ptr = &C; break; // INC C DEC C
					case 2:  ptr = &D; break; // INC D DEC D
					case 3:  ptr = &E; break; // INC E DEC E
					case 4:  ptr = &H; break; // INC H DEC H
					case 5:  ptr = &L; break; // INC L DEC L
					default: ptr = &A; break; // INC A DEC A
				}
				if (opcode.r == 4) {
					unset_flag(SUBTRACTION_FLAG);
					set_half_carry_addition(*ptr, 1);
					*ptr += 1;
				} else {
					set_flag(SUBTRACTION_FLAG);
					set_half_carry_subtraction(*ptr, 1);
					*ptr -= 1;
				}
				if (*ptr == 0) {
					set_flag(ZERO_FLAG);
				} else {
					unset_flag(ZERO_FLAG);
				}
			}
			break;
		case 6:
			opcode.sz = 2; opcode.tcyc = 8;
			switch(opcode.m) {
				case 0: B = PC1(); break; // LD B,n8
				case 1: C = PC1(); break; // LD C,n8
				case 2: D = PC1(); break; // LD D,n8
				case 3: E = PC1(); break; // LD E,n8
				case 4: H = PC1(); break; // LD H,n8
				case 5: L = PC1(); break; // LD L,n8
				case 6: bus.set(getHL(), PC1()); opcode.tcyc = 12; break; // LD [HL],n8
				case 7: A = PC1(); break;  // LD A,n8
				default: break;
			}
			break;
		case 7:
			switch (opcode.m) {
				case 0:  rlca(); break; // RLCA
				case 1:  rrca(); break; // RRCA
				case 2:   rla(); break; // RLA
				case 3:   rra(); break; // RRA
				case 4:   daa(); break; // DAA
				case 5:   cpl(); break; // CPL
				case 6:   scf(); break; // SCF
				case 7:   ccf(); break; // CCF
				default:         break;
			}
			break;
		default:
			break;
	}
}


void CPU::execute_1_ops(Opcode& opcode) {
	if (opcode.r == 6) {
		if (opcode.m == 6) {
			is_halt = true;
			opcode.sz = 1; opcode.tcyc = 4;
		} else {
			// LD r8,[HL] (tested)
			uint8_t r8 = bus.fetch(getHL());
			opcode.tcyc = 8;
			switch(opcode.m) {
				case 0:  B = r8; break;
				case 1:  C = r8; break;
				case 2:  D = r8; break;
				case 3:  E = r8; break;
				case 4:  H = r8; break;
				case 5:  L = r8; break;
				default: A = r8; break;
			}
		}
	} else {
		uint8_t r8 = A; // determined by opcode.r
		switch(opcode.r) {
			case 0:  r8 = B; break;
			case 1:  r8 = C; break;
			case 2:  r8 = D; break;
			case 3:  r8 = E; break;
			case 4:  r8 = H; break;
			case 5:  r8 = L; break;
			default: r8 = A; break;
		}

		if (opcode.m == 6) {
			// LD [HL],r8 (tested)
			opcode.tcyc = 8;
			bus.set(getHL(), r8);

		} else {
			// LD r8,r8 (tested)
			switch(opcode.m) {
				case 0:  B = r8; break;
				case 1:  C = r8; break;
				case 2:  D = r8; break; // DEBUG MODE NOT ADDED
				case 3:  E = r8; break;
				case 4:  H = r8; break;
				case 5:  L = r8; break;
				default: A = r8; break;
			}

		}

	}
}


uint8_t carry;

void CPU::set_half_carry_addition(uint8_t a8, uint8_t r8) {
	if ( ( (a8 & 0xF) + (r8 & 0xF) )  > 0xF ) {
		set_flag(HALF_CARRY_FLAG);
	} else {
		unset_flag(HALF_CARRY_FLAG);
	}
}

void CPU::set_half_carry_subtraction(uint8_t a8, uint8_t r8) {
	if ( (r8 & 0xF) > (a8 & 0xF) ) {
		set_flag(HALF_CARRY_FLAG);
	} else {
		unset_flag(HALF_CARRY_FLAG);
	}
}

void CPU::set_carry_addition(uint8_t a8, uint8_t r8) {
	if ( ( a8 + r8) > 0xFF ) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
}

void CPU::set_carry_subtraction(uint8_t a8, uint8_t r8) {
	if ( r8 > a8 ) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
}

void CPU::add_a(uint8_t r8) {
	uint8_t prev_a = A;
	A = (uint8_t)(A + r8);
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	unset_flag(SUBTRACTION_FLAG);
	set_half_carry_addition(prev_a, r8);
	set_carry_addition(prev_a, r8);
}

void CPU::adc_a(uint8_t r8) {
	uint8_t prev_a = A;
	A = (uint8_t)(A + r8 + get_flag(CARRY_FLAG));
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	unset_flag(SUBTRACTION_FLAG);
	if ( ( (prev_a & 0xF) + (r8 & 0xF) + get_flag(CARRY_FLAG) ) > 0xF) {
		set_flag(HALF_CARRY_FLAG);
	} else {
		unset_flag(HALF_CARRY_FLAG);
	}
	if ( ( (prev_a & 0xFF) + (r8 & 0xFF) + get_flag(CARRY_FLAG) ) > 0xFF) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
}

void CPU::sub_a(uint8_t r8) {
	uint8_t prev_a = A;
	A = (uint8_t)(A - r8);
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	set_flag(SUBTRACTION_FLAG);
	set_half_carry_subtraction(prev_a, r8);
	set_carry_subtraction(prev_a, r8);
}

void CPU::sbc_a(uint8_t r8) {
	uint8_t prev_a = A;
	A = (uint8_t)(A - r8 - get_flag(CARRY_FLAG));
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	set_flag(SUBTRACTION_FLAG);
	if ( (r8 & 0xF) + get_flag(CARRY_FLAG) > (prev_a & 0xF) ) {
		set_flag(HALF_CARRY_FLAG);
	} else {
		unset_flag(HALF_CARRY_FLAG);
	}
	if ( (r8 & 0xFF) + get_flag(CARRY_FLAG) > (prev_a & 0xFF) ) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
}

void CPU::and_a(uint8_t r8) {
	A = A & r8;
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	unset_flag(SUBTRACTION_FLAG);
	set_flag(HALF_CARRY_FLAG);
	unset_flag(CARRY_FLAG);
}

void CPU::xor_a(uint8_t r8) {
	A = A ^ r8;
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
	unset_flag(CARRY_FLAG);
}

void CPU::or_a(uint8_t r8) {
	A = A | r8;
	if (A == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	unset_flag(SUBTRACTION_FLAG);
	unset_flag(HALF_CARRY_FLAG);
	unset_flag(CARRY_FLAG);
}

void CPU::cp_a(uint8_t r8) {
	uint8_t prev_a = A;
	uint8_t cp_val = (uint8_t)(A - r8);
	if (cp_val == 0) { set_flag(ZERO_FLAG); } else { unset_flag(ZERO_FLAG); }
	set_flag(SUBTRACTION_FLAG);
	set_half_carry_subtraction(prev_a, r8);
	set_carry_subtraction(prev_a, r8);
}


void CPU::execute_2_ops(Opcode& opcode) {
	uint8_t r8 = A;
	uint8_t prev_carry = get_flag(CARRY_FLAG);

	switch (opcode.r) {
		case 0:  r8 = B ; break;
		case 1:  r8 = C ; break;
		case 2:  r8 = D ; break;
		case 3:  r8 = E ; break;
		case 4:  r8 = H ; break;
		case 5:  r8 = L ; break;
		case 6:  r8 = bus.fetch(getHL()) ; opcode.tcyc = 8; break;
		default: r8 = A ; break;
	}

	switch (opcode.m) {
		case 0: add_a(r8) ; break; // ADD A,r8 ADD A,[HL]
		case 1: adc_a(r8) ; break; // ADC A,r8 ADC A,[HL]
		case 2: sub_a(r8) ; break; // SUB A,r8 SUB A,[HL]
		case 3: sbc_a(r8) ; break; // SBC A,r8 SBC A,[HL]
		case 4: and_a(r8) ; break; // AND A,r8 AND A,[HL]
		case 5: xor_a(r8) ; break; // XOR A,r8 XOR A,[HL]
		case 6:  or_a(r8) ; break; //  OR A,r8  OR A,[HL]
		case 7:  cp_a(r8) ; break; //  CP A,r8  CP A,[HL]
		default:            break;
	}

	if (opcode.r == 7) {
		if (opcode.m == 2) {
			set_flag(ZERO_FLAG);
			unset_flag(HALF_CARRY_FLAG);
			unset_flag(CARRY_FLAG);
		}
		if (opcode.m == 3) {
			if (prev_carry == 1) {
				set_flag(CARRY_FLAG);
			} else {
				unset_flag(CARRY_FLAG);
			}
		}
		if (opcode.m == 5) {
			set_flag(ZERO_FLAG);
			unset_flag(SUBTRACTION_FLAG);
			unset_flag(HALF_CARRY_FLAG);
			unset_flag(CARRY_FLAG);
		}
		if (opcode.m == 7) {
			set_flag(ZERO_FLAG);
			unset_flag(HALF_CARRY_FLAG);
			unset_flag(CARRY_FLAG);
		}
	}
}


void CPU::pushn16(uint16_t n16) {
	uint8_t msb = (n16 >> 8);
	uint8_t lsb = n16 & 0xFF;
	setSP(getSP() - 1);
	bus.set(getSP(), msb);
	setSP(getSP() - 1);
	bus.set(getSP(), lsb);
}

uint16_t CPU::popn16() {
	uint8_t lsb = bus.fetch(getSP());
	setSP(getSP() + 1);
	uint8_t msb = bus.fetch(getSP());
	setSP(getSP() + 1);
	return (uint16_t)((msb << 8) + lsb);
}

void CPU::calla16(uint16_t n16) {
	bus.m_tick();
	pushn16(PC + 3); // as call operations are 3-bytes
	PC = n16;
	jump_flag = true;
}

void CPU::rst(uint16_t n16) {
	bus.m_tick();
	pushn16(PC + 1); // as call operations are 3-bytes
	PC = n16;
	jump_flag = true;
}

void CPU::execute_3_ops(Opcode& opcode) {
	uint8_t e8 = 0;
	uint16_t n16 = 0;
	switch(opcode.r) {
	case 0:
		opcode.tcyc = 8;
		if (opcode.m < 4) {
			bus.m_tick();
			if (opcode.m == 0 && get_flag(ZERO_FLAG) == 0) { // RET NZ
				opcode.tcyc = 20;
				opcode.sz = 0;
				PC = popn16();
				bus.m_tick();
			}
			if (opcode.m == 1 && get_flag(ZERO_FLAG) == 1) { // RET Z
				opcode.tcyc = 20;
				opcode.sz = 0;
				PC = popn16();
				bus.m_tick();
			}
			if (opcode.m == 2 && get_flag(CARRY_FLAG) == 0) { // RET NC
				opcode.tcyc = 20;
				opcode.sz = 0;
				PC = popn16();
				bus.m_tick();
			}
			if (opcode.m == 3 && get_flag(CARRY_FLAG) == 1) { // RET C
				opcode.tcyc = 20;
				opcode.sz = 0;
				PC = popn16();
				bus.m_tick();
			}
		} else {
			switch(opcode.m) {
			case 4: // LDH [a8],A
				opcode.sz = 2; opcode.tcyc = 12;
				bus.set((uint16_t)(0xFF00 + PC1()), A);
				break; 
			case 5: // ADD SP,e8
				opcode.sz = 2; opcode.tcyc = 16;
				unset_flag(ZERO_FLAG);
				unset_flag(SUBTRACTION_FLAG);
				e8 = PC1();
				set_half_carry_addition(SP & 0xFF, e8);
				set_carry_addition(SP & 0xFF, e8);
				setSP((uint16_t)(getSP() + convert_e8_to_decimal(e8)));
				bus.m_tick();
				bus.m_tick();
				break;
			case 6: // LDH A,[a8]
				opcode.sz = 2; opcode.tcyc = 12;
				A = bus.fetch((uint16_t)(0xFF00 + PC1()));
				break;
			case 7: // LD HL,SP+e8
				opcode.sz = 2; opcode.tcyc = 12;
				e8 = PC1();
				unset_flag(ZERO_FLAG);
				unset_flag(SUBTRACTION_FLAG);
				set_half_carry_addition(SP & 0xFF, e8);
				set_carry_addition(SP & 0xFF, e8);
				setHL((uint16_t)(getSP() + convert_e8_to_decimal(e8)));
				bus.m_tick();
				break;
			default: break;
			}
		}
		break;
	case 1:
		switch(opcode.m) {
			case 0: setBC(popn16()); opcode.tcyc = 12; break; // POP BC
			case 2: setDE(popn16()); opcode.tcyc = 12; break; // POP DE
			case 4: setHL(popn16()); opcode.tcyc = 12; break; // POP HL
			case 6: setAF(popn16()); opcode.tcyc = 12; break; // POP AF

			case 1: PC = popn16(); bus.m_tick(); opcode.tcyc = 16; opcode.sz = 0; break; // RET
			case 3: PC = popn16(); bus.m_tick(); opcode.tcyc = 16; opcode.sz = 0; IME = 1; break; // RETI
			case 5: opcode.sz = 0; PC = getHL(); break; // JP HL
			case 7: setSP(getHL()); opcode.tcyc = 8; bus.m_tick(); break; // LD SP,HL
			default:
				break;
		}
		break;
	case 2:
		switch(opcode.m) {
		case 0: // JP NZ, a16
		case 1: // JP  Z, a16
		case 2: // JP NC, a16
		case 3: // JP  C, a16
			opcode.sz = 3; opcode.tcyc = 12;
			n16 = (PC2() << 8) + PC1();
			if (opcode.m == 0 && get_flag(ZERO_FLAG) == 0) {
				opcode.tcyc = 16;
				opcode.sz = 0;
				PC = n16;
				bus.m_tick();
			}
			if (opcode.m == 1 && get_flag(ZERO_FLAG) == 1) {
				opcode.tcyc = 16;
				opcode.sz = 0;
				PC = n16;
				bus.m_tick();
			}
			if (opcode.m == 2 && get_flag(CARRY_FLAG) == 0) {
				opcode.tcyc = 16;
				opcode.sz = 0;
				PC = n16;
				bus.m_tick();
			}
			if (opcode.m == 3 && get_flag(CARRY_FLAG) == 1) {
				opcode.tcyc = 16;
				opcode.sz = 0;
				PC = n16;
				bus.m_tick();
			}
			break;
		case 4: // LDH [C],A
			opcode.tcyc = 8;
			bus.set((uint16_t)(0xFF00 + C), A);
			break;
		case 5: // LD [a16],A
			opcode.tcyc = 16; opcode.sz = 3;
			bus.set((uint16_t)( (PC2() << 8) + PC1() ), A);
			break;
		case 6: // LDH A,[C]
			opcode.tcyc = 8;
			A = bus.fetch((uint16_t)(0xFF00 + C));
			break;
		case 7: // LD A,[a16]
			opcode.tcyc = 16; opcode.sz = 3;
			A = bus.fetch((uint16_t)( (PC2() << 8) + PC1() ));
			break;
		default:
			break;
		}
		break;
	case 3:
		switch(opcode.m) {
			case 0: // JP a16
				PC = (PC2() << 8) + PC1();
				bus.m_tick();
				opcode.sz = 0; opcode.tcyc = 16;
				break;
			case 1: // PREFIX (CB)
				opcode.sz = 1; opcode.tcyc = 4; // I assume CB and t-cycle of instruction add together to get overall t-cyc value?
				opcode = extract_lmr(PC1());
				execute_cb_ops(opcode);
				break;
			case 6: IME = 0; break; // DI
			case 7: set_IME = 1; break; // EI use set_IME flag to delay effect of IME by one instruction
			default:
				break;
		}
		break;
	case 4:
		opcode.tcyc = 12; opcode.sz = 3;
		n16 = (uint16_t)((PC2() << 8) + PC1());
		if (opcode.m == 0 && get_flag(ZERO_FLAG) == 0) { // CALL NZ,a16
			opcode.tcyc = 24;
			opcode.sz = 0;
			calla16(n16);
		}
		if (opcode.m == 1 && get_flag(ZERO_FLAG) == 1) { // CALL Z,a16
			opcode.tcyc = 24;
			opcode.sz = 0;
			calla16(n16);
		}
		if (opcode.m == 2 && get_flag(CARRY_FLAG) == 0) { // CALL NC,a16
			opcode.tcyc = 24;
			opcode.sz = 0;
			calla16(n16);
		}
		if (opcode.m == 3 && get_flag(CARRY_FLAG) == 1) { // CALL C,a16
			opcode.tcyc = 24;
			opcode.sz = 0;
			calla16(n16);	
		}
		break;
	case 5:
		opcode.tcyc = 16;
		switch(opcode.m) {
			case 0: bus.m_tick(); pushn16(getBC()); break; // PUSH BC
			case 2: bus.m_tick(); pushn16(getDE()); break; // PUSH DE
			case 4: bus.m_tick(); pushn16(getHL()); break; // PUSH HL
			case 6: bus.m_tick(); pushn16(getAF()); break; // PUSH AF
			case 1: // CALL a16
				calla16((uint16_t)((PC2() << 8) + PC1()));
				opcode.sz = 0; opcode.tcyc = 24; 
				break;
			default: break;
		}
		break;
	case 6:
		opcode.sz = 2; opcode.tcyc = 8;
		switch (opcode.m) {
		case 0: add_a(PC1()); break; // ADD A,n8
		case 1: adc_a(PC1()); break; // ADC A,n8
		case 2: sub_a(PC1()); break; // SUB A,n8
		case 3: sbc_a(PC1()); break; // SBC A,n8
		case 4: and_a(PC1()); break; // AND A,n8
		case 5: xor_a(PC1()); break; // XOR A,n8
		case 6:  or_a(PC1()); break; //  OR A,n8
		case 7:  cp_a(PC1()); break; //  CP A,n8
		default:            break;
		}
		break;
	case 7:
		opcode.tcyc = 16;
		opcode.sz = 0;
		switch (opcode.m) {
		case 0:  rst(0x0000); break; // RST $00
		case 1:  rst(0x0008); break; // RST $08
		case 2:  rst(0x0010); break; // RST $10
		case 3:  rst(0x0018); break; // RST $18
		case 4:  rst(0x0020); break; // RST $20
		case 5:  rst(0x0028); break; // RST $28
		case 6:  rst(0x0030); break; // RST $30
		case 7:  rst(0x0038); break; // RST $38
		default:                  break;
		}
		break;
	default:
		break;
	}
	return;
}


uint8_t CPU::rlc(uint8_t r8) {
	uint8_t bit7 = r8 >> 7;
	if (bit7 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	r8 = r8 << 1;
	r8 = r8 | bit7;
	return r8;
}

uint8_t CPU::rrc(uint8_t r8) {
	uint8_t bit0 = r8 & 0b1;
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	r8 = r8 >> 1;
	r8 = r8 | (bit0 << 7);
	return r8;
}

uint8_t CPU::rl(uint8_t r8) {
	uint8_t bit7 = r8 >> 7;
	r8 = r8 << 1;
	r8 = r8 | get_flag(CARRY_FLAG);
	if (bit7 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	return r8;
}

uint8_t CPU::rr(uint8_t r8) {
	uint8_t bit0 = r8 & 0b1;
	r8 = r8 >> 1;
	r8 = r8 | (get_flag(CARRY_FLAG) << 7);
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	return r8;
}

uint8_t CPU::sla(uint8_t r8) {
	uint8_t bit7 = r8 >> 7;
	r8 = r8 << 1;
	if (bit7 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	return r8;
}

uint8_t CPU::sra(uint8_t r8) {
	uint8_t bit0 = r8 & 0b1;
	uint8_t bit7 = (r8 >> 7);
	r8 = r8 >> 1;
	r8 = r8 | (bit7 << 7);
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	return r8;
}

uint8_t CPU::swap(uint8_t r8) {
	uint8_t msb = (r8 & 0xF0) >> 4;
	uint8_t lsb = r8 & 0xF;
	unset_flag(CARRY_FLAG);
	return (uint8_t)( (lsb << 4) + msb );
}

uint8_t CPU::srl(uint8_t r8) {
	uint8_t bit0 = r8 & 0b1;
	r8 = r8 >> 1;
	r8 = r8 & 0x7F;
	if (bit0 == 1) {
		set_flag(CARRY_FLAG);
	} else {
		unset_flag(CARRY_FLAG);
	}
	return r8;	
}

void CPU::execute_cb_ops(Opcode& opcode) {
	uint8_t sz_increment = 2; // DEPRECATED THESE (WILL CLEAN LATER)
	uint8_t tcyc_increment = 8; // DEPRECATED THESE (WILL CLEAN LATER)
	uint8_t* val = &A;
	uint8_t val_noref = A;
	uint8_t calc_val = 0;
	switch (opcode.l) {
	case 0:
		unset_flag(SUBTRACTION_FLAG);
		unset_flag(HALF_CARRY_FLAG);
		switch(opcode.r) {
			case 0:  val = &B; break;
			case 1:  val = &C; break;
			case 2:  val = &D; break;
			case 3:  val = &E; break;
			case 4:  val = &H; break;
			case 5:  val = &L; break;
			default: break;
		}

		calc_val = *val;
		if (opcode.r == 6) {
			tcyc_increment = 16;
			calc_val = bus.fetch(getHL());
		}

		switch (opcode.m) {
			case 0:  calc_val =  rlc(calc_val); break;
			case 1:  calc_val =  rrc(calc_val); break;
			case 2:  calc_val =   rl(calc_val); break;
			case 3:  calc_val =   rr(calc_val); break;
			case 4:  calc_val =  sla(calc_val); break;
			case 5:  calc_val =  sra(calc_val); break;
			case 6:  calc_val = swap(calc_val); break;
			case 7:  calc_val =  srl(calc_val); break;
			default: break;
		}

		if (calc_val == 0) {
			set_flag(ZERO_FLAG);
		} else {
			unset_flag(ZERO_FLAG);
		}

		if (opcode.r == 6) {
			tcyc_increment = 16;
			bus.set(getHL(), calc_val);
		} else {
			*val = calc_val;
		}
		break;
	case 1: // BIT b,r BIT b,[HL]
		switch(opcode.r) {
			case 0:  val_noref = B; break;
			case 1:  val_noref = C; break;
			case 2:  val_noref = D; break;
			case 3:  val_noref = E; break;
			case 4:  val_noref = H; break;
			case 5:  val_noref = L; break;
			case 6:  val_noref = bus.fetch(getHL()); tcyc_increment = 12; break;
			default: break;
		}
		unset_flag(SUBTRACTION_FLAG);
		set_flag(HALF_CARRY_FLAG);
		if ( ( (val_noref >> (int)(opcode.m) ) & 0b1 ) == 0) {
			set_flag(ZERO_FLAG);
		} else {
			unset_flag(ZERO_FLAG);
		}
		break;
	case 2: // RES b,r RES b,[HL]
	case 3: // SET b,r SET b,[HL]
		
		val = &A;
		switch(opcode.r) {
			case 0:  val = &B; break;
			case 1:  val = &C; break;
			case 2:  val = &D; break;
			case 3:  val = &E; break;
			case 4:  val = &H; break;
			case 5:  val = &L; break;
			default: break;
		}

		calc_val = *val;
		if (opcode.r == 6) {
			tcyc_increment = 16;
			calc_val = bus.fetch(getHL());
		}

		if (opcode.l == 2) {
			calc_val = calc_val & ~(0b1 << opcode.m);
		} else {
			calc_val = calc_val | (0b1 << opcode.m);
		}

		if (opcode.r == 6) {
			tcyc_increment = 16;
			bus.set(getHL(), calc_val);
		} else {
			*val = calc_val;
		}

		break;
	default:
		break;
	}

	// WAS PREVIOUSLY INCREMENTING, THIS WILL BE CLEANED LATER
	opcode.sz = sz_increment;
	opcode.tcyc = tcyc_increment;
}

