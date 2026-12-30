/*
 * Tools mount_path_string functions test program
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

#include <common.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_libcerror.h"
#include "regf_test_libcpath.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../regftools/mount_path_string.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define ESCAPE_CHARACTER (system_character_t) '^'
#else
#define ESCAPE_CHARACTER (system_character_t) '\\'
#endif

/* Tests the mount_path_string_copy_hexadecimal_to_integer_32_bit function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit(
     void )
{
	system_character_t error_string[ 5 ] = { '2', '0', 'Z', '8', 0 };
	system_character_t string[ 5 ]       = { '2', '0', '2', '8', 0 };
	libcerror_error_t *error             = NULL;
	uint32_t value_32bit                 = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x2028 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          NULL,
	          4,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          0,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          (size_t) SSIZE_MAX + 1,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          error_string,
	          4,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_from_key_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_path_string_copy_from_key_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t key_path3[ 5 ]       = { 't', 'e', 0x2028, 't', 0 };
	system_character_t key_path4[ 5 ]       = { 't', 'e', '\\', 't', 0 };
	system_character_t key_path5[ 5 ]       = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t key_path3[ 7 ]       = { 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t key_path4[ 5 ]       = { 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	system_character_t key_path5[ 5 ]       = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
#if defined( WINAPI ) || defined( __MINGW32__ )
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
#else
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '2', 'f', 't', 0 };
#endif
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	system_character_t key_path1[ 5 ]       = { 't', 'e', 's', 't', 0 };
	system_character_t key_path2[ 5 ]       = { 't', 'e', 0x03, 't', 0 };
	system_character_t expected_path1[ 5 ]  = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error                = NULL;
	system_character_t *path                = NULL;
	size_t path_size                        = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path1,
	          5 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path2,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path2,
	          8 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path3,
	          4,
	          &error );
#else
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path3,
	          6,
	          &error );
#endif
	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );
#else
	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 61 );
#endif
	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path3,
	          14 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path4,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path4,
	          8 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path5,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path5,
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_from_key_path(
	          NULL,
	          &path_size,
	          key_path1,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_key_path(
	          &path,
	          NULL,
	          key_path1,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          NULL,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path1,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_to_key_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_path_string_copy_to_key_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t expected_key_path3[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', 0x2028, 't', 0 };
	system_character_t expected_key_path4[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]             = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t expected_key_path3[ 8 ] = { LIBREGF_SEPARATOR, 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t expected_key_path4[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]             = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif

	system_character_t expected_key_path1[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t expected_key_path2[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', 0x03, 't', 0 };
	system_character_t expected_key_path5[ 6 ] = { LIBREGF_SEPARATOR, 't', 'e', LIBREGF_SEPARATOR, 't', 0 };
	system_character_t path1[ 6 ]              = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t path5[ 6 ]              = { LIBCPATH_SEPARATOR, 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	libcerror_error_t *error                   = NULL;
	system_character_t *key_path               = NULL;
	size_t key_path_size                       = 0;
	int result                                 = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 6 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path1,
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path2,
	          8,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 9 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path2,
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path3,
	          14,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 15 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = memory_compare(
	          key_path,
	          expected_key_path3,
	          6 );
#else
	result = memory_compare(
	          key_path,
	          expected_key_path3,
	          8 );
#endif
	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path4,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 7 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path4,
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path5,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key_path",
	 key_path );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "key_path_size",
	 key_path_size,
	 (size_t) 7 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          key_path,
	          expected_key_path5,
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 key_path );

	key_path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_to_key_path(
	          NULL,
	          5,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path1,
	          0,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path1,
	          (size_t) SSIZE_MAX + 1,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          NULL,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path1,
	          5,
	          &key_path,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( key_path != NULL )
	{
		memory_free(
		 key_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests extra edge cases and error paths of mount_path_string functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_path_string_extra(
     void )
{
	system_character_t hex_lower[ 5 ]          = { '2', '0', 'a', 'f', 0 };
	system_character_t key_path_ctrl[ 5 ]      = { '\\', 'a', 0x7f, 'b', 0 };
	system_character_t path_esc_sep[ 7 ]       = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'x', '2', 'f', 0 };
	system_character_t path_esc_7f[ 7 ]        = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'x', '7', 'f', 0 };
	system_character_t path_esc_bad_x[ 7 ]     = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'x', '4', '1', 0 };
	system_character_t path_esc_short_x[ 5 ]   = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'x', 0 };
	system_character_t path_esc_bad_hex[ 7 ]   = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'x', 'z', 'z', 0 };
	system_character_t path_esc_u_sur[ 13 ]    = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', 'd', '8', '0', '0', 0 };
	system_character_t path_esc_u_nonc[ 13 ]   = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', 'f', 'd', 'd', '0', 0 };
	system_character_t path_esc_u_bad[ 13 ]    = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '4', '1', 0 };
	system_character_t path_esc_u_short[ 6 ]   = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'U', '0', 0 };
	system_character_t path_esc_u_hex[ 13 ]    = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'U', 'z', 'z', 'z', 'z', 'z', 'z', 'z', 'z', 0 };
	system_character_t path_esc_unknown[ 5 ]   = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 'q', 0 };
	system_character_t path_esc_trail[ 4 ]     = { LIBCPATH_SEPARATOR, 'a', ESCAPE_CHARACTER, 0 };

	libcerror_error_t *error     = NULL;
	system_character_t *key_path = NULL;
	system_character_t *path     = NULL;
	size_t key_path_size         = 0;
	size_t path_size             = 0;
	uint32_t value_32bit         = 0;
	int result                   = 0;

	/* Lowercase hex digits 'a'-'f'
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          hex_lower,
	          4,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x20af );

	/* Control character escaping in copy_from_key_path
	 */
	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path_ctrl,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 path );

	path = NULL;

	/* Valid escape sequences in copy_to_key_path
	 */
	result = mount_path_string_copy_to_key_path(
	          path_esc_sep,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path_esc_7f,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 key_path );

	key_path = NULL;

	result = mount_path_string_copy_to_key_path(
	          path_esc_u_sur,
	          12,
	          &key_path,
	          &key_path_size,
	          &error );

	if( result == 1 )
	{
		memory_free(
		 key_path );

		key_path = NULL;
	}
	else if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = mount_path_string_copy_to_key_path(
	          path_esc_u_nonc,
	          12,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 key_path );

	key_path = NULL;

	/* Invalid escape sequences -> -1
	 */
	result = mount_path_string_copy_to_key_path(
	          path_esc_bad_x,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_short_x,
	          4,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_bad_hex,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_u_bad,
	          12,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_u_short,
	          5,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_u_hex,
	          12,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_unknown,
	          4,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_key_path(
	          path_esc_trail,
	          3,
	          &key_path,
	          &key_path_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )
	/* Test malloc failures
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_from_key_path(
	          &path,
	          &path_size,
	          key_path_ctrl,
	          4,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	regf_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_to_key_path(
	          path_esc_sep,
	          6,
	          &key_path,
	          &key_path_size,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( key_path != NULL )
		{
			memory_free(
			 key_path );

			key_path = NULL;
		}
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( key_path != NULL )
	{
		memory_free(
		 key_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc REGF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] REGF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc REGF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] REGF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	REGF_TEST_UNREFERENCED_PARAMETER( argc )
	REGF_TEST_UNREFERENCED_PARAMETER( argv )

	REGF_TEST_RUN(
	 "mount_path_string_copy_hexadecimal_to_integer_32_bit",
	 regf_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit )

	REGF_TEST_RUN(
	 "mount_path_string_copy_from_key_path",
	 regf_test_tools_mount_path_string_copy_from_key_path )

	REGF_TEST_RUN(
	 "mount_path_string_copy_to_key_path",
	 regf_test_tools_mount_path_string_copy_to_key_path )

	REGF_TEST_RUN(
	 "mount_path_string_extra",
	 regf_test_tools_mount_path_string_extra )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

