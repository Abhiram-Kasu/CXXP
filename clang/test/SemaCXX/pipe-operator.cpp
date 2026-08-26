// RUN: %clang_cc1 -std=c++23 -verify %s

int id(int x) { return x; }
double add_half(double x) { return x + 0.5; }

void accepts_int(int);
void accepts_double(double);

void basic() {
  int x = 42;
  auto y = x |> [](int z) { return z; };
  static_assert(__is_same(decltype(y), int));
  accepts_int(y);
}

void function_pointer() {
  int x = 7;
  auto y = x |> id;
  accepts_int(y);
}

void chained() {
  int x = 1;
  auto y = x |> [](int z) { return z + 1; } |> add_half;
  static_assert(__is_same(decltype(y), double));
  accepts_double(y);
}

void not_callable_rhs() {
  int x = 1;
  (void)(x |> 0); // expected-error {{called object type 'int' is not a function or function pointer}}
}

void wrong_arity_rhs() {
  int x = 1;
  (void)(x |> []() { return 0; }); // expected-error {{no matching function for call to object of type '(lambda at}}
                                   // expected-note@-1 {{candidate function not viable: requires 0 arguments, but 1 was provided}}
                                   // expected-note@-2 {{conversion candidate of type 'int (*)()'}}
}
