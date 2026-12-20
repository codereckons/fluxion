//======================================================================================================================
/*
  FLUXION - Post-Modern Automatic Derivation based on generalized hyperdual numbers
  Copyright : FLUXION Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <test.hpp>

#include <cstddef>
#include <sstream>

TTS_CASE_TPL("hyperdual<T, N> has 2^N components of type T", flx::scalar_real_types)
<typename T>(tts::type<T>)
{
  TTS_CONSTEXPR_EQUAL((flx::hyperdual<T, 1>::static_dimension), 2);
  TTS_CONSTEXPR_EQUAL((flx::hyperdual<T, 2>::static_dimension), 4);
  TTS_CONSTEXPR_EQUAL((flx::hyperdual<T, 3>::static_dimension), 8);
  TTS_CONSTEXPR_EQUAL((flx::hyperdual<T, 4>::static_dimension), 16);

  TTS_CONSTEXPR_EQUAL((std::tuple_size<flx::hyperdual<T, 2>>::value), 4ULL);
  TTS_TYPE_IS((std::tuple_element_t<0, flx::hyperdual<T, 2>>), T);

  TTS_CONSTEXPR_EXPECT((flx::concepts::hyperdual<flx::hyperdual<T, 2>>));
  TTS_CONSTEXPR_EXPECT((flx::concepts::hyperdual<eve::wide<flx::hyperdual<T, 2>>>));
  TTS_CONSTEXPR_EXPECT_NOT(flx::concepts::hyperdual<T>);
  TTS_CONSTEXPR_EXPECT(flx::concepts::base<T>);
  TTS_CONSTEXPR_EXPECT(flx::concepts::base<eve::wide<T>>);

  TTS_CONSTEXPR_EQUAL((sizeof(eve::wide<flx::hyperdual<T, 2>>)), 4 * sizeof(eve::wide<T>));
};

TTS_CASE("The deduction guides deduce an order equal to log2 of the value count")
{
  // The second parameter is the order, not the number of components.
  TTS_TYPE_IS((decltype(flx::hyperdual {1.0, 2.0})), (flx::hyperdual<double, 1>));
  TTS_TYPE_IS((decltype(flx::hyperdual {1.0f, 2.0f, 3.0f, 4.0f})), (flx::hyperdual<float, 2>));
};

TTS_CASE("The deduction guide deduces the base type from the values that are not integers")
{
  double high = 1.0;
  float  low  = 2.0f;

  TTS_TYPE_IS((decltype(flx::hyperdual {1.5f, 2})), (flx::hyperdual<float, 1>));
  TTS_TYPE_IS((decltype(flx::hyperdual {1, 2.5})), (flx::hyperdual<double, 1>));
  TTS_TYPE_IS((decltype(flx::hyperdual {1, 2, 3.5f, 4})), (flx::hyperdual<float, 2>));
  TTS_TYPE_IS((decltype(flx::hyperdual {1, 2})), (flx::hyperdual<int, 1>));
  TTS_EXPECT_NOT_COMPILES(high, low, { (flx::hyperdual {high, low}); });
  TTS_EXPECT_NOT_COMPILES(high, low, { (flx::hyperdual {1, high, 3, low}); });
};

TTS_CASE("The value list constructor takes base values and integers")
{
  flx::hyperdual<float, 1> mixed {1.5f, 2};

  TTS_EQUAL(get<0>(mixed), 1.5f);
  TTS_EQUAL(get<1>(mixed), 2.0f);
};

TTS_CASE("The value list constructor is disabled for a real of a type other than the base type")
{
  float  low  = 1.5f;
  double high = 2.0;

  TTS_EXPECT_NOT_COMPILES(low, high, { (flx::hyperdual<float, 1> {low, high}); });
  TTS_EXPECT_NOT_COMPILES(low, high, { (flx::hyperdual<double, 1> {low, high}); });
};

enum class scoped : int
{
  one = 1
};

TTS_CASE("No constructor takes a bool, an enumeration, or a std::byte")
{
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, bool>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, bool, float>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, scoped>));
  TTS_CONSTEXPR_EXPECT_NOT(
      (std::is_constructible_v<flx::hyperdual<float, 1>, scoped, flx::as_var>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, scoped, scoped>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, std::byte>));
};

TTS_CASE("The constant and variable constructors accept a base value or an integer only")
{
  TTS_CONSTEXPR_EXPECT((std::is_constructible_v<flx::hyperdual<float, 1>, float>));
  TTS_CONSTEXPR_EXPECT((std::is_constructible_v<flx::hyperdual<float, 1>, float, flx::as_var>));
  TTS_CONSTEXPR_EXPECT((std::is_constructible_v<flx::hyperdual<float, 1>, int>));
  TTS_CONSTEXPR_EXPECT((std::is_constructible_v<flx::hyperdual<float, 1>, int, flx::as_var>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<float, 1>, double>));
  TTS_CONSTEXPR_EXPECT_NOT(
      (std::is_constructible_v<flx::hyperdual<float, 1>, double, flx::as_var>));
  TTS_CONSTEXPR_EXPECT_NOT((std::is_constructible_v<flx::hyperdual<double, 1>, float>));
};

TTS_CASE("A hyperdual is not built from a tuple")
{
  TTS_CONSTEXPR_EXPECT_NOT(
      (std::is_constructible_v<flx::hyperdual<double, 1>, kumi::tuple<double, double>>));
};

TTS_CASE("A hyperdual is not built or assigned from a hyperdual of another base type")
{
  TTS_CONSTEXPR_EXPECT_NOT(
      (std::is_constructible_v<flx::hyperdual<double, 1>, flx::hyperdual<float, 1>>));
  TTS_CONSTEXPR_EXPECT_NOT(
      (std::is_assignable_v<flx::hyperdual<double, 1>&, flx::hyperdual<float, 2> const&>));
};

TTS_CASE("A constant has zero derivatives, and a variable has a 1 in each single-unit component")
{
  // Bit i of a component index says the component carries unit i.
  flx::hyperdual<double, 2> constant(2.5);

  TTS_EQUAL(get<0>(constant), 2.5);
  TTS_EQUAL(get<1>(constant), 0.0);
  TTS_EQUAL(get<3>(constant), 0.0);

  flx::hyperdual<double, 2> variable(2.5, flx::as_var {});

  TTS_EQUAL(get<0>(variable), 2.5);
  TTS_EQUAL(get<1>(variable), 1.0);
  TTS_EQUAL(get<2>(variable), 1.0);
  TTS_EQUAL(get<3>(variable), 0.0);
};

TTS_CASE("Lane i of a wide of hyperduals has lane i of each component wide")
{
  eve::wide<double, 2>                    first {1.0, 3.0};
  eve::wide<double, 2>                    second {2.0, 4.0};
  eve::wide<flx::hyperdual<double, 1>, 2> pair(first, second);

  TTS_EQUAL(pair.get(1), (flx::hyperdual<double, 1> {3.0, 4.0}));
  TTS_EQUAL(get<1>(pair.get(1)), 4.0);
};

TTS_CASE("A wide built from a hyperdual broadcasts each component")
{
  flx::hyperdual<double, 2>            variable(2.5, flx::as_var {});
  eve::wide<flx::hyperdual<double, 2>> broad(variable);

  TTS_EQUAL(get<0>(broad), eve::wide<double> {2.5});
  TTS_EQUAL(get<1>(broad), eve::wide<double> {1.0});
  TTS_EQUAL(get<3>(broad), eve::wide<double> {0.0});
};

TTS_CASE("operator<< prints a hyperdual as a sum of unit terms")
{
  flx::hyperdual<double, 2> variable(2.5, flx::as_var {});
  std::ostringstream        stream;

  stream << variable;

  TTS_EQUAL(stream.str(), std::string {"2.5 + 1e1 + 1e2 + 0e12"});
};
