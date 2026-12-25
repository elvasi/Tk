# Tk build file.
#
# Two different programs are both called "tk" here; do not mix them:
#
#   make            builds build/tk, the C bootstrap 0.7.0
#                   (src/tk.c). It is the first-build tool and the
#                   reference interpreter/test runner. Its build
#                   syntax is the old one, via generated C:
#                     ./build/tk build hello.tk -o hello.tke
#
#   make bootstrap  uses that C bootstrap once to build the
#                   Tk-written driver, then proves the driver
#                   compiles itself byte-identically
#                   (build/tk_stage1 == build/tk_stage2).
#                   The driver is the real 0.9.x compiler and uses
#                   positional output, no -o:
#                     ./build/tk_stage1 build hello.tk [output]
#                     ./build/tk_stage1 run hello.tk
#
# Most test targets below run the C bootstrap (build/tk) because it
# is the reference; `make suite` and `make trap-test` also exercise
# the Tk driver. Run `make help` for the target list.
#
CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
EXEEXT := .exe
else
EXEEXT :=
endif

TK := build/tk$(EXEEXT)

all: $(TK)

help:
	@echo "make            C bootstrap 0.7.0 -> build/tk (old syntax: build file.tk -o out.tke)"
	@echo "make bootstrap  Tk-written driver -> build/tk_stage1 (positional: build file.tk [output])"
	@echo "make test       C reference interpreter suite"
	@echo "make test-native generated-C native suite"
	@echo "make suite      Tk driver suite (native build+run, check ok/reject)"
	@echo "make trap-test  runtime traps in native/interp/C/generated-C"
	@echo "make clean      remove build outputs"

.PHONY: help

windows-ucrt64:
	bash tools/windows-ucrt64.sh

gen: $(TK)
	./$(TK) run tools/gen_compact_aliases.tk > src/compact_aliases.h
	./$(TK) run tools/gen_keywords.tk > src/keywords.h

$(TK): src/tk.c src/compact_aliases.h src/keywords.h
	mkdir -p build
	$(CC) $(CFLAGS) src/tk.c -o $(TK) $(LDLIBS)

test: $(TK)
	./$(TK) --version
	./$(TK) check examples/hello.tk
	./$(TK) check examples/math.tk
	./$(TK) check examples/compact_names.tk
	./$(TK) check examples/while.tk
	./$(TK) check examples/calendar.tk
	./$(TK) run tests/valid_while.tk
	./$(TK) check tests/valid_types.tk
	./$(TK) keywords > build/keywords.txt
	! ./$(TK) check tests/invalid_reserved_keyword.tk
	./$(TK) ast examples/math.tk > build/math.ast.json
	./$(TK) run examples/hello.tk
	./$(TK) run examples/math.tk
	./$(TK) run examples/compact_names.tk
	./$(TK) run examples/compact.tk
	./$(TK) run examples/arrays.tk
	./$(TK) run tests/arrays.tk
	! ./$(TK) check tests/invalid_array_immutable.tk
	./$(TK) run tests/file_io.tk
	! ./$(TK) check tests/invalid_file_io.tk
	./$(TK) run tests/audit_regressions.tk
	./$(TK) run tests/for_loops.tk
	./$(TK) run tests/correctness_regressions.tk
	./$(TK) run tests/literals.tk
	./$(TK) run tests/logic_precedence.tk
	./$(TK) run tests/bol_comparison.tk
	./$(TK) run tests/out_values.tk
	./$(TK) run tests/out_bool_multi.tk
	! ./$(TK) check tests/invalid_int_comparison.tk
	! ./$(TK) check tests/invalid_chained_comparison.tk
	! ./$(TK) check tests/invalid_int_literal.tk
	! ./$(TK) check tests/invalid_escape.tk
	! ./$(TK) check tests/invalid_bare_push.tk
	! ./$(TK) check tests/invalid_assign_expr.tk
	./$(TK) run tests/module_main.tk
	./$(TK) run tests/structs_enums_match.tk
	./$(TK) run tests/everyday_tools.tk
	./$(TK) run stdlib/math.tk
	./$(TK) run examples/structs_enums_match.tk
	! ./$(TK) check tests/invalid_struct_field.tk
	! ./$(TK) check tests/invalid_match_exhaustive.tk
	! ./$(TK) check tests/invalid_enum_variant.tk
	! ./$(TK) check tests/invalid_module_cycle_a.tk
	! ./$(TK) check tests/invalid_module_missing.tk
	! ./$(TK) check tests/invalid_break_outside_loop.tk
	! ./$(TK) check tests/invalid_duplicate_parameter.tk
	! ./$(TK) check tests/invalid_void_value.tk
	! ./$(TK) check tests/invalid_array_equality.tk
	! ./$(TK) check tests/invalid_float_remainder.tk
	! ./$(TK) check tests/invalid_continue_outside_loop.tk
	! ./$(TK) check tests/invalid_arg_count.tk
	! ./$(TK) check tests/invalid_unknown_type.tk
	! ./$(TK) check tests/invalid_unknown_struct_field.tk
	./$(TK) run tests/valid_functions.tk
	./$(TK) run tests/math_stdlib.tk
	./$(TK) run stdlib/bitops.tk
	./$(TK) run stdlib/bytecell.tk
	./$(TK) run stdlib/u128.tk
	./$(TK) run stdlib/utf8_stream.tk
	./$(TK) run compiler/token_record.tk
	./$(TK) run compiler/selfhost_lexer.tk
	./$(TK) run compiler/file_scanner.tk
	./$(TK) run compiler/parser.tk
	./$(TK) run compiler/type_checker.tk
	./$(TK) run compiler/interpreter.tk
	./$(TK) run compiler/codegen.tk
	./$(TK) run compiler/byte_writer.tk
	./$(TK) run compiler/elf_writer.tk
	./$(TK) run compiler/native_codegen.tk
	./$(TK) run compiler/win64_codegen.tk
	./$(TK) run tests/geom_stdlib.tk
	./$(TK) run tests/compact_registry.tk
	./$(TK) run tests/logic_values.tk
	./$(TK) run tests/interpreter_semantics_104.tk
	./$(TK) run bench/cpu_call_stack.tk
	./$(TK) check bench/prime_count.tk
	./$(TK) check bench/cpu_function_calls.tk
	./$(TK) check bench/cpu_branch.tk
	./$(TK) check bench/cpu_call_stack.tk
	./$(TK) check bench/startup.tk
	./$(TK) run compiler/front_end_tables.tk
	./$(TK) run compiler/status_format.tk
	./$(TK) run compiler/lexer_core.tk
	./$(TK) run compiler/lexer_stream.tk
	./$(TK) run compiler/type_rules.tk
	./$(TK) run tests/type_rules.tk
	./$(TK) run compiler/ast_validate.tk
	./$(TK) run tests/ast_validate.tk
	./$(TK) run compiler/parser_state.tk
	./$(TK) run tests/parser_state.tk
	./$(TK) run compiler/token_cursor.tk
	./$(TK) run tests/token_cursor.tk
	./$(TK) run compiler/type_layout.tk
	./$(TK) run tests/type_layout.tk
	./$(TK) run compiler/loop_control.tk
	./$(TK) run tests/loop_control.tk
	./$(TK) run compiler/format_rules.tk
	./$(TK) run tests/format_rules.tk
	./$(TK) run compiler/token_layout.tk
	./$(TK) run tests/lexer_core.tk
	./$(TK) run tests/lexer_stream.tk
	./$(TK) run tests/status_format.tk
	./$(TK) run project/status.tks
	! ./$(TK) check tests/invalid_string.tk
	! ./$(TK) check tests/invalid_comment.tk
	! ./$(TK) check tests/invalid_const_assign.tk
	! ./$(TK) check tests/invalid_len_int.tk
	! ./$(TK) check tests/invalid_undeclared_assign.tk
	! ./$(TK) check tests/invalid_array_eq_var.tk
	! ./$(TK) check tests/invalid_syntax.tk
	! ./$(TK) check tests/invalid_type.tk
	! ./$(TK) check tests/invalid_call.tk
	! ./$(TK) run tests/invalid_immutable.tk
	./$(TK) run compiler/primitive_types.tk
	./$(TK) run tests/primitive_types.tk
	./$(TK) run tests/narrow_ints.tk
	./$(TK) run tests/break_fix2_regressions.tk
	./$(TK) run tests/break_fix3_regressions.tk
	./$(TK) run tests/host.tk
	./$(TK) run examples/sys_host.tk
	! ./$(TK) check tests/invalid_void_return_value.tk
	! ./$(TK) check tests/invalid_enum_literal_equality.tk
	! ./$(TK) check tests/invalid_field_string_index_assign.tk
	! ./$(TK) check tests/invalid_for_in_call_int.tk
	! ./$(TK) check tests/invalid_range_bound_string.tk
	! ./$(TK) check tests/invalid_range_step_string.tk
	! ./$(TK) check tests/invalid_module_body.tk
	./$(TK) run stdlib/base64.tk
	./$(TK) run stdlib/hex.tk
	./$(TK) run tests/block_scope.tk
	./$(TK) run tests/compound_assign.tk
	./$(TK) run examples/block_scope.tk
	./$(TK) run tests/array_homogeneity.tk
	./$(TK) run tests/struct_no_comma.tk
	! ./$(TK) check tests/invalid_assign_before_decl.tk
	! ./$(TK) check tests/invalid_use_before_decl.tk
	! ./$(TK) check tests/invalid_use_after_block.tk
	! ./$(TK) check tests/invalid_compound_undeclared.tk
	! ./$(TK) check tests/invalid_shadow_immutable.tk
	! ./$(TK) check tests/invalid_match_bind_assign.tk
	./$(TK) run compiler/type_semantics.tk
	./$(TK) run tests/type_semantics.tk

bootstrap: $(TK)
	sh tools/bootstrap.sh

test-native: $(TK)
	./$(TK) build tests/block_scope.tk -o build/block_scope.tke
	./build/block_scope.tke
	./$(TK) build examples/math.tk -o build/math.tke
	./build/math.tke
	./$(TK) build tests/math_stdlib.tk -o build/math_stdlib.tke
	./build/math_stdlib.tke
	./$(TK) build stdlib/bitops.tk -o build/bitops.tke
	./build/bitops.tke
	./$(TK) build stdlib/bytecell.tk -o build/bytecell.tke
	./build/bytecell.tke
	./$(TK) build stdlib/u128.tk -o build/u128.tke
	./build/u128.tke
	./$(TK) build stdlib/utf8_stream.tk -o build/utf8_stream.tke
	./build/utf8_stream.tke
	./$(TK) build compiler/token_record.tk -o build/token_record.tke
	./$(TK) build compiler/selfhost_lexer.tk -o build/selfhost_lexer.tke
	./$(TK) build compiler/file_scanner.tk -o build/file_scanner.tke
	./$(TK) build compiler/win64_codegen.tk -o build/win64_codegen.tke
	./build/token_record.tke
	./build/selfhost_lexer.tke
	./build/file_scanner.tke
	./$(TK) build compiler/parser.tk -o build/parser.tke
	./build/parser.tke
	./$(TK) build compiler/type_checker.tk -o build/type_checker.tke
	./build/type_checker.tke
	./$(TK) build compiler/interpreter.tk -o build/interpreter.tke
	./build/interpreter.tke
	./$(TK) build compiler/codegen.tk -o build/codegen.tke
	./build/codegen.tke
	./$(TK) build compiler/byte_writer.tk -o build/byte_writer.tke
	./build/byte_writer.tke
	./$(TK) build compiler/elf_writer.tk -o build/elf_writer.tke
	./build/elf_writer.tke
	@chmod +x build/tk_elf_test && ./build/tk_elf_test | grep -qx "Tk ELF" && echo "Tk ELF executable: PASS"
	./$(TK) build compiler/pe_writer.tk -o build/pe_writer.tke
	./build/pe_writer.tke
	./$(TK) build compiler/native_codegen.tk -o build/native_codegen.tke
	./build/native_codegen.tke
	@chmod +x build/tk_native_test && ./build/tk_native_test > build/tk_native_out.txt && grep -qx 45 build/tk_native_out.txt && grep -qx 55 build/tk_native_out.txt && grep -qx 42 build/tk_native_out.txt && grep -qx "Tk strings work" build/tk_native_out.txt && grep -qx 15 build/tk_native_out.txt && grep -qx 84 build/tk_native_out.txt && grep -qx 4 build/tk_native_out.txt && grep -qx 99 build/tk_native_out.txt && grep -qx 40 build/tk_native_out.txt && grep -qx 179 build/tk_native_out.txt && grep -qx 5 build/tk_native_out.txt && grep -qx "hello fs" build/tk_native_out.txt && grep -qx 65 build/tk_native_out.txt && grep -qx 67 build/tk_native_out.txt && grep -qx "hello tk" build/tk_native_out.txt && grep -qx ell build/tk_native_out.txt && grep -qx 6 build/tk_native_out.txt && grep -qx 1 build/tk_native_out.txt && echo "Tk source-to-ELF executable: PASS"
	@if command -v as >/dev/null && command -v ld >/dev/null; then as build/codegen_test.s -o build/codegen_test.o && ld build/codegen_test.o -o build/codegen_test && ./build/codegen_test > build/codegen_out.txt && grep -qx "45 true true" build/codegen_out.txt && grep -qx "true false" build/codegen_out.txt && echo "Tk codegen executable: PASS"; fi
	./build/win64_codegen.tke
	./$(TK) build tests/geom_stdlib.tk -o build/geom_stdlib.tke
	./build/geom_stdlib.tke
	./$(TK) build tests/compact_registry.tk -o build/compact_registry.tke
	./build/compact_registry.tke
	./$(TK) build tests/logic_values.tk -o build/logic_values.tke
	./$(TK) build tests/interpreter_semantics_104.tk -o build/interpreter_semantics_104.tke
	./build/interpreter_semantics_104.tke
	./build/logic_values.tke
	./$(TK) build bench/cpu_call_stack.tk -o build/cpu_call_stack.tke
	./$(TK) build bench/startup.tk -o build/startup.tke
	./$(TK) build compiler/front_end_tables.tk -o build/compiler_frontend_tables.tke
	./$(TK) build compiler/status_format.tk -o build/status_format.tke
	./$(TK) build compiler/type_rules.tk -o build/type_rules.tke
	./build/type_rules.tke
	./$(TK) build tests/type_rules.tk -o build/type_rules_test.tke
	./build/type_rules_test.tke
	./$(TK) build compiler/ast_validate.tk -o build/ast_validate.tke
	./build/ast_validate.tke
	./$(TK) build tests/ast_validate.tk -o build/ast_validate_test.tke
	./build/ast_validate_test.tke
	./$(TK) build compiler/parser_state.tk -o build/parser_state.tke
	./build/parser_state.tke
	./$(TK) build tests/parser_state.tk -o build/parser_state_test.tke
	./build/parser_state_test.tke
	./$(TK) build compiler/token_cursor.tk -o build/token_cursor.tke
	./$(TK) build compiler/type_layout.tk -o build/type_layout.tke
	./$(TK) build tests/type_layout.tk -o build/type_layout_test.tke
	./$(TK) build compiler/primitive_types.tk -o build/primitive_types.tke
	./$(TK) build tests/primitive_types.tk -o build/primitive_types_test.tke
	./$(TK) build compiler/type_semantics.tk -o build/type_semantics.tke
	./$(TK) build tests/type_semantics.tk -o build/type_semantics_test.tke
	./$(TK) build compiler/loop_control.tk -o build/loop_control.tke
	./$(TK) build tests/loop_control.tk -o build/loop_control_test.tke
	./$(TK) build compiler/format_rules.tk -o build/format_rules.tke
	./$(TK) build tests/format_rules.tk -o build/format_rules_test.tke
	./build/token_cursor.tke
	./build/type_layout.tke
	./build/type_layout_test.tke
	./build/primitive_types.tke
	./build/primitive_types_test.tke
	./build/type_semantics.tke
	./build/type_semantics_test.tke
	./build/loop_control.tke
	./build/loop_control_test.tke
	./build/format_rules.tke
	./build/format_rules_test.tke
	./$(TK) build tests/token_cursor.tk -o build/token_cursor_test.tke
	./build/token_cursor_test.tke
	./$(TK) build compiler/lexer_core.tk -o build/lexer_core.tke
	./$(TK) build compiler/lexer_stream.tk -o build/lexer_stream.tke
	./$(TK) build compiler/token_layout.tk -o build/token_layout.tke
	./$(TK) build tests/lexer_core.tk -o build/lexer_core_test.tke
	./$(TK) build tests/lexer_stream.tk -o build/lexer_stream_test.tke
	./$(TK) build tests/status_format.tk -o build/status_format_test.tke
	./$(TK) build project/status.tks -o build/project_status.tke
	./build/startup.tke
	./build/compiler_frontend_tables.tke
	./build/status_format.tke
	./build/lexer_core.tke
	./build/lexer_stream.tke
	./build/token_layout.tke
	./build/lexer_core_test.tke
	./build/lexer_stream_test.tke
	./build/status_format_test.tke
	./build/project_status.tke
	./build/cpu_call_stack.tke
	./$(TK) build examples/compact_names.tk -o build/compact_names.tke
	./build/compact_names.tke
	./$(TK) build examples/native.tk -o build/native.tke
	./build/native.tke
	./$(TK) build examples/compact.tk -o build/compact.tke
	./build/compact.tke
	./$(TK) build examples/arrays.tk -o build/arrays.tke
	./build/arrays.tke
	./$(TK) build tests/arrays.tk -o build/arrays_test.tke
	./build/arrays_test.tke
	./$(TK) build tests/file_io.tk -o build/file_io_test.tke
	./build/file_io_test.tke
	./$(TK) build tests/audit_regressions.tk -o build/audit_regressions.tke
	./build/audit_regressions.tke
	./$(TK) build tests/for_loops.tk -o build/for_loops.tke
	./build/for_loops.tke
	./$(TK) build tests/correctness_regressions.tk -o build/correctness_regressions.tke
	./build/correctness_regressions.tke
	./$(TK) build tests/module_main.tk -o build/module_main.tke
	./build/module_main.tke
	./$(TK) build tests/structs_enums_match.tk -o build/structs_enums_match.tke
	./build/structs_enums_match.tke
	./$(TK) build tests/everyday_tools.tk -o build/everyday_tools.tke
	./build/everyday_tools.tke
	./$(TK) build examples/while.tk -o build/while.tke
	./build/while.tke
	./$(TK) build examples/calendar.tk -o build/calendar.tke
	./build/calendar.tke
	./$(TK) build tests/narrow_ints.tk -o build/narrow_ints.tke
	./build/narrow_ints.tke

benchmark: $(TK)
	./$(TK) build bench/cpu_loop.tk -o build/cpu_loop.tke
	./$(TK) build bench/prime_count.tk -o build/prime_count.tke
	./$(TK) build bench/cpu_function_calls.tk -o build/cpu_function_calls.tke
	./$(TK) build bench/cpu_branch.tk -o build/cpu_branch.tke
	./$(TK) build bench/cpu_call_stack.tk -o build/cpu_call_stack.tke
	./$(TK) build bench/startup.tk -o build/startup.tke
	./$(TK) build compiler/front_end_tables.tk -o build/compiler_frontend_tables.tke
	./$(TK) build compiler/status_format.tk -o build/status_format.tke
	./$(TK) build compiler/lexer_core.tk -o build/lexer_core.tke
	./$(TK) build compiler/lexer_stream.tk -o build/lexer_stream.tke
	./$(TK) build compiler/token_layout.tk -o build/token_layout.tke
	./$(TK) build tests/lexer_core.tk -o build/lexer_core_test.tke
	./$(TK) build tests/lexer_stream.tk -o build/lexer_stream_test.tke
	./$(TK) build tests/status_format.tk -o build/status_format_test.tke
	./$(TK) build project/status.tks -o build/project_status.tke
	@echo ===== CPU loop 10M =====
	time ./build/cpu_loop.tke
	@echo ===== CPU loop 50M =====
	@echo ===== CPU loop 100M =====
	@echo ===== CPU loop 200M =====
	@echo ===== CPU loop 500M =====
	@echo ===== Prime count 10K =====
	time ./build/prime_count.tke
	@echo ===== Prime count 100K =====
	@echo ===== Prime count 1M =====
	@echo ===== Function call workload =====
	time ./build/cpu_function_calls.tke
	@echo ===== Branch workload =====
	time ./build/cpu_branch.tke
	@echo ===== Call-stack workload =====
	time ./build/cpu_call_stack.tke
	@echo ===== Minimal startup workload =====
	time ./build/startup.tke
	@echo ===== Tk compiler keyword foundation =====
	
benchmark-scaling: $(TK)
	@echo ===== Same-kernel scaling: 50M / 100M / 200M / 500M =====


# Controlled target benchmark: identical recurrence kernel at 10M/100M/500M.
# Run while plugged in, with a fixed Windows power mode and no heavy background tasks.
benchmark-target: $(TK)
	./$(TK) build bench/cpu_loop.tk -o build/cpu_loop_10m.tke
	@echo "===== Warm-up (not recorded) ====="
	@./build/cpu_loop_10m.tke > /dev/null
	@echo "===== Five controlled rounds; record elapsed seconds ====="

benchmark-startup: $(TK)
	./$(TK) build bench/startup.tk -o build/startup.tke
	@echo ===== Minimal process startup: 20 launches =====
	@for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do time ./build/startup.tke; done

benchmark-repeat: benchmark
	@echo ===== 100M loop: 5 runs =====
	@echo ===== 500M loop: 5 runs =====
	@echo ===== Prime 1M: 5 runs =====

benchmark-build: $(TK)
	@echo ===== Build 500M executable =====
	@echo ===== Build 1M prime executable =====
	@echo ===== Executable sizes =====

token-layout: $(TK)
	./$(TK) run compiler/token_layout.tk

token-layout-native: $(TK)
	./$(TK) build compiler/token_layout.tk -o build/token_layout.tke
	./build/token_layout.tke

operator-model: $(TK)

operator-model-native: $(TK)

calendar: $(TK)
	./$(TK) run examples/calendar.tk

calendar-native: $(TK)
	./$(TK) build examples/calendar.tk -o build/calendar.tke
	./build/calendar.tke

clean:
	rm -f build/tk build/tk.exe build/*.tke build/*.tkgen.c build/*.ast.json build/keywords.txt

.PHONY: all windows-ucrt64 test test-native token-layout token-layout-native operator-model operator-model-native precedence-model precedence-model-native parser-model parser-model-native ast-model ast-model-native calendar calendar-native benchmark benchmark-target benchmark-scaling benchmark-startup benchmark-repeat benchmark-build clean

precedence-model: $(TK)

precedence-model-native: $(TK)

parser-model: $(TK)

parser-model-native: $(TK)

ast-model: $(TK)
	./$(TK) run compiler/type_rules.tk
	./$(TK) run tests/type_rules.tk
	./$(TK) run compiler/ast_validate.tk
	./$(TK) run tests/ast_validate.tk
	./$(TK) run compiler/parser_state.tk
	./$(TK) run tests/parser_state.tk
	./$(TK) run compiler/token_cursor.tk
	./$(TK) run tests/token_cursor.tk

ast-model-native: $(TK)
	./$(TK) build compiler/type_rules.tk -o build/type_rules.tke
	./build/type_rules.tke
	./$(TK) build tests/type_rules.tk -o build/type_rules_test.tke
	./build/type_rules_test.tke
	./$(TK) build compiler/ast_validate.tk -o build/ast_validate.tke
	./build/ast_validate.tke
	./$(TK) build tests/ast_validate.tk -o build/ast_validate_test.tke
	./build/ast_validate_test.tke
	./$(TK) build compiler/parser_state.tk -o build/parser_state.tke
	./build/parser_state.tke
	./$(TK) build tests/parser_state.tk -o build/parser_state_test.tke
	./build/parser_state_test.tke
	./$(TK) build compiler/token_cursor.tk -o build/token_cursor.tke
	./build/token_cursor.tke
	./$(TK) build tests/token_cursor.tk -o build/token_cursor_test.tke
	./build/token_cursor_test.tke

.PHONY: feature-models feature-models-native
feature-models: $(TK)
	./$(TK) run compiler/loop_control.tk
	./$(TK) run compiler/format_rules.tk

feature-models-native: $(TK)
	$(MAKE) test-native


# Runtime trap tests in every backend (native, Tk interpreter,
# C reference, generated C). Builds the C bootstrap first if needed,
# then the Tk driver stage1 via bootstrap when missing.
trap-test: $(TK)
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	sh tools/trap_tests.sh

.PHONY: trap-test

# Tk-native harness: no C bootstrap, shell test logic, or Python.
suite:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	./build/tk_stage1 suite

fuzz-tk:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	./build/tk_stage1 build tools/fuzz.tk build/fuzz >/dev/null
	./build/fuzz 70

count-tokens:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	./build/tk_stage1 build tools/count_tokens.tk build/count_tokens >/dev/null
	./build/count_tokens

.PHONY: suite fuzz-tk count-tokens socket-test

socket-test:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	sh tools/socket_test.sh

boot-test:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	sh tools/boot_test.sh

.PHONY: boot-test

# Windows PE emulation (needs the unicorn Python package): builds
# tk.exe, runs `tk.exe build hello.tk hello.exe` in the emulator,
# then runs the produced hello.exe. Regression test for the
# clean-build crash (ReadFile DWORD byte count loaded as qword).
# Also covers `tk.exe run`/`tk.exe test` (PE temp + CreateProcess
# spawn; the Linux exec routine used to crash run on Windows),
# argument passing, sys_host()==1 and sys_run() on Windows.
win-test:
	@test -x build/tk_stage1 || sh tools/bootstrap.sh
	./build/tk_stage1 build compiler/driver.tk build/tk_win_test.exe
	mkdir -p build/win_test
	printf 'out("Hello, Tk!")\n' > build/win_test/hello.tk
	cd build/win_test && python3 ../../tools/win_emulate.py ../tk_win_test.exe "tk.exe build hello.tk hello.exe" hello.tk
	cd build/win_test && python3 ../../tools/win_emulate.py winemu-out/hello.exe "hello.exe"
	cd build/win_test && out=$$(python3 ../../tools/win_emulate.py ../tk_win_test.exe "tk.exe run hello.tk" hello.tk) && echo "$$out" && echo "$$out" | grep -q "Hello, Tk!"
	printf 'out(argv(1))\nout(argv(2))\nout(sys_host())\n' > build/win_test/args.tk
	cd build/win_test && out=$$(python3 ../../tools/win_emulate.py ../tk_win_test.exe "tk.exe run args.tk one two" args.tk) && echo "$$out" && echo "$$out" | grep -qx "one" && echo "$$out" | grep -qx "two" && echo "$$out" | grep -qx "1"
	cd build/win_test && out=$$(python3 ../../tools/win_emulate.py ../tk_win_test.exe "tk.exe test hello.tk" hello.tk) && echo "$$out" && echo "$$out" | grep -q "Hello, Tk!"
	./build/tk_stage1 build examples/hello.tk build/win_test/hello.exe
	printf 'out(sys_run("hello.exe","",""))\n' > build/win_test/spawn.tk
	cd build/win_test && out=$$(python3 ../../tools/win_emulate.py ../tk_win_test.exe "tk.exe run spawn.tk" spawn.tk hello.exe) && echo "$$out" && echo "$$out" | grep -q "Hello, Tk!" && echo "$$out" | grep -qx "0"
	@echo "win-test PASS"

.PHONY: win-test
