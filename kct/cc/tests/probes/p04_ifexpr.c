#if -1 < 0
long f1() { return 1; }
#else
long f1() { return 0; }
#endif
#if -1 < 0u
long f2() { return 1; }
#else
long f2() { return 0; }
#endif
#if -1 / 2 == 0
long f3() { return 1; }
#else
long f3() { return 0; }
#endif
#if -7 % 3 == -1
long f4() { return 1; }
#else
long f4() { return 0; }
#endif
#if 7 % -3 == 1
long f5() { return 1; }
#else
long f5() { return 0; }
#endif
#if -1 >> 1 == -1
long f6() { return 1; }
#else
long f6() { return 0; }
#endif
#if 0xffffffffffffffff == -1
long f7() { return 1; }
#else
long f7() { return 0; }
#endif
#if 0xffffffffffffffff > 0
long f8() { return 1; }
#else
long f8() { return 0; }
#endif
#if -1 > 0u
long f9() { return 1; }
#else
long f9() { return 0; }
#endif
#if (0 - 1u) > 0
long f10() { return 1; }
#else
long f10() { return 0; }
#endif
#if 18446744073709551615u == -1
long f11() { return 1; }
#else
long f11() { return 0; }
#endif
#if 9223372036854775807 > 0
long f12() { return 1; }
#else
long f12() { return 0; }
#endif
#if 0x8000000000000000 > 0
long f13() { return 1; }
#else
long f13() { return 0; }
#endif
#if 1 ? 2 : 3
long f14() { return 1; }
#else
long f14() { return 0; }
#endif
#if 0 ? 2 : 3
long f15() { return 1; }
#else
long f15() { return 0; }
#endif
#if (1 ? -1 : 0u) > 0
long f16() { return 1; }
#else
long f16() { return 0; }
#endif
#if ~0 == -1
long f17() { return 1; }
#else
long f17() { return 0; }
#endif
#if ~0u > 0
long f18() { return 1; }
#else
long f18() { return 0; }
#endif
#if !0 + !5
long f19() { return 1; }
#else
long f19() { return 0; }
#endif
#if 3 & 5 | 2 ^ 7
long f20() { return 1; }
#else
long f20() { return 0; }
#endif
#if 1 << 62 > 0
long f21() { return 1; }
#else
long f21() { return 0; }
#endif
#if 010 == 8
long f22() { return 1; }
#else
long f22() { return 0; }
#endif
#if 0x1F == 31
long f23() { return 1; }
#else
long f23() { return 0; }
#endif
#if 10UL == 10
long f24() { return 1; }
#else
long f24() { return 0; }
#endif
#if 07L == 7
long f25() { return 1; }
#else
long f25() { return 0; }
#endif
#if 1LL + 1ull == 2
long f26() { return 1; }
#else
long f26() { return 0; }
#endif
#if (2 + 3) * 4 == 20
long f27() { return 1; }
#else
long f27() { return 0; }
#endif
#if 2 + 3 * 4 == 14
long f28() { return 1; }
#else
long f28() { return 0; }
#endif
#if 100 / 7 * 7 + 100 % 7 == 100
long f29() { return 1; }
#else
long f29() { return 0; }
#endif
#if -(-9223372036854775807 - 1) < 0
long f30() { return 1; }
#else
long f30() { return 0; }
#endif
#if 5 > 3 > 0
long f31() { return 1; }
#else
long f31() { return 0; }
#endif
#if 1 == 1 == 1
long f32() { return 1; }
#else
long f32() { return 0; }
#endif
#if 0 || 1 && 0
long f33() { return 1; }
#else
long f33() { return 0; }
#endif
#if 1 || 1 / 0
long f34() { return 1; }
#else
long f34() { return 0; }
#endif
#if 0 && 1 / 0
long f35() { return 1; }
#else
long f35() { return 0; }
#endif
#if 1 ? 1 : 1 / 0
long f36() { return 1; }
#else
long f36() { return 0; }
#endif
#if 'a' == 97
long f37() { return 1; }
#else
long f37() { return 0; }
#endif
#if '\n' == 10
long f38() { return 1; }
#else
long f38() { return 0; }
#endif
#if '\377' == 255
long f39() { return 1; }
#else
long f39() { return 0; }
#endif
#if '\x41' == 65
long f40() { return 1; }
#else
long f40() { return 0; }
#endif
#if '\0' == 0
long f41() { return 1; }
#else
long f41() { return 0; }
#endif
#if '\'' == 39
long f42() { return 1; }
#else
long f42() { return 0; }
#endif
#if undefined_name == 0
long f43() { return 1; }
#else
long f43() { return 0; }
#endif
#if +3 == 3
long f44() { return 1; }
#else
long f44() { return 0; }
#endif
#if -0 == 0
long f45() { return 1; }
#else
long f45() { return 0; }
#endif
long main() { return 0; }
