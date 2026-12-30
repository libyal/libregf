/*
 * Synthetic REGF test data generators
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _REGF_TEST_DATA_H )
#define _REGF_TEST_DATA_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

uint8_t *regf_test_data_generate_hive(
          size_t *data_size );

uint8_t *regf_test_data_generate_transaction_log(
          size_t *data_size );

int regf_test_data_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _REGF_TEST_DATA_H ) */
