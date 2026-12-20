//======================================================================================================================
/*
  FLUXION - Post-Modern Automatic Derivation based on generalized hyperdual numbers
  Copyright : FLUXION Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <test.hpp>

TTS_CASE("variables<Is...> returns a hyperdual of order sizeof...(Is) for each named argument")
{
  // variables<Is...> hands out the units, one index per argument, and unit i reads at component
  // 1 << i.
  TTS_TYPE_IS((decltype(flx::variable<2>(1.0))), (flx::hyperdual<double, 2>));
  TTS_TYPE_IS((decltype(flx::variables<0, 1>(1.0, 2.0))),
              (kumi::tuple<flx::hyperdual<double, 2>, flx::hyperdual<double, 2>>));

  TTS_TYPE_IS((decltype(flx::variables<0>(1.0, 2.0))),
              (kumi::tuple<flx::hyperdual<double, 1>, double>));

  TTS_TYPE_IS((decltype(flx::variables<0, 0>(1.0))), (kumi::tuple<flx::hyperdual<double, 2>>));
};

TTS_CASE("variable<N> sets a 1 in each single-unit component")
{
  auto single = flx::variable<2>(2.5);

  TTS_EQUAL(get<0>(single), 2.5);
  TTS_EQUAL(get<1>(single), 1.0);
  TTS_EQUAL(get<2>(single), 1.0);
  TTS_EQUAL(get<3>(single), 0.0);
};

TTS_CASE("variables<0, 1> sets unit 0 on the first argument and unit 1 on the second")
{
  auto [ x, y ] = flx::variables<0, 1>(10.0, -2.3);

  TTS_EQUAL(get<0>(x), 10.0);
  TTS_EQUAL(get<1>(x), 1.0);
  TTS_EQUAL(get<2>(x), 0.0);
  TTS_EQUAL(get<0>(y), -2.3);
  TTS_EQUAL(get<1>(y), 0.0);
  TTS_EQUAL(get<2>(y), 1.0);
};

TTS_CASE(
    "An argument named twice in variables gets two units, and an unnamed one stays a base value")
{
  auto [ a, b, c ] = flx::variables<0, 0, 1>(1.5, 2.5, 3.5);

  TTS_EQUAL(get<1>(a), 1.0);
  TTS_EQUAL(get<2>(a), 1.0);
  TTS_EQUAL(get<4>(a), 0.0);
  TTS_EQUAL(get<4>(b), 1.0);
  TTS_EQUAL(get<1>(b), 0.0);
  TTS_EQUAL(get<2>(b), 0.0);
  TTS_EQUAL(c, 3.5);
};

TTS_CASE("variables with a wide argument seeds every named argument as a wide of hyperduals")
{
  auto [ x, y ] = flx::variables<0, 1>(eve::wide<double> {2.5}, -1.0);

  TTS_TYPE_IS((decltype(x)), (eve::wide<flx::hyperdual<double, 2>>));
  TTS_EQUAL(get<0>(x), eve::wide<double> {2.5});
  TTS_EQUAL(get<1>(x), eve::wide<double> {1.0});
  TTS_EQUAL(get<2>(x), eve::wide<double> {0.0});
  TTS_EQUAL(get<2>(y), eve::wide<double> {1.0});
};

TTS_CASE("variable<N> of a wide returns a wide of hyperduals seeded in each lane")
{
  auto broad = flx::variable<2>(eve::wide<double> {2.5});

  TTS_TYPE_IS((decltype(broad)), (eve::wide<flx::hyperdual<double, 2>>));
  TTS_EQUAL(get<0>(broad), eve::wide<double> {2.5});
  TTS_EQUAL(get<1>(broad), eve::wide<double> {1.0});
  TTS_EQUAL(get<3>(broad), eve::wide<double> {0.0});
};
