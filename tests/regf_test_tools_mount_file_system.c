/*
 * Tools mount_file_system type test program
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
#include <file_stream.h>
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_functions.h"
#include "regf_test_libbfio.h"
#include "regf_test_libcerror.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../regftools/mount_file_system.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define REGF_TEST_PATH_ROOT		_SYSTEM_STRING( "\\" )
#define REGF_TEST_PATH_SOFTWARE		_SYSTEM_STRING( "\\Software" )
#define REGF_TEST_PATH_SOFTWARE_CHILD	_SYSTEM_STRING( "\\Software\\Child" )
#define REGF_TEST_PATH_NO_SUCH_KEY	_SYSTEM_STRING( "\\NoSuchKey" )
#else
#define REGF_TEST_PATH_ROOT		_SYSTEM_STRING( "/" )
#define REGF_TEST_PATH_SOFTWARE		_SYSTEM_STRING( "/Software" )
#define REGF_TEST_PATH_SOFTWARE_CHILD	_SYSTEM_STRING( "/Software/Child" )
#define REGF_TEST_PATH_NO_SUCH_KEY	_SYSTEM_STRING( "/NoSuchKey" )
#endif /* defined( WINAPI ) || defined( __MINGW32__ ) */

#if defined( WINAPI )
#define REGF_TEST_ESCAPED_VALID		_SYSTEM_STRING( "A^x5cB^x1fC^^D" )
#define REGF_TEST_ESCAPED_INVALID_HEX	_SYSTEM_STRING( "A^x42C" )
#define REGF_TEST_ESCAPED_INVALID_CHAR	_SYSTEM_STRING( "A^q" )
#define REGF_TEST_ESCAPED_TRAILING	_SYSTEM_STRING( "A^" )
#define REGF_TEST_ESCAPED_SHORT_HEX	_SYSTEM_STRING( "A^x0" )
#define REGF_TEST_ESCAPED_BAD_HEX	_SYSTEM_STRING( "A^xzz" )
#else
#define REGF_TEST_ESCAPED_VALID		_SYSTEM_STRING( "A\\x2fB\\x1fC\\\\D" )
#define REGF_TEST_ESCAPED_INVALID_HEX	_SYSTEM_STRING( "A\\x42C" )
#define REGF_TEST_ESCAPED_INVALID_CHAR	_SYSTEM_STRING( "A\\q" )
#define REGF_TEST_ESCAPED_TRAILING	_SYSTEM_STRING( "A\\" )
#define REGF_TEST_ESCAPED_SHORT_HEX	_SYSTEM_STRING( "A\\x0" )
#define REGF_TEST_ESCAPED_BAD_HEX	_SYSTEM_STRING( "A\\xzz" )
#endif /* defined( WINAPI ) */

#if !defined( LIBREGF_HAVE_BFIO )

LIBREGF_EXTERN \
int libregf_file_open_file_io_handle(
     libregf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libregf_error_t **error );

#endif /* !defined( LIBREGF_HAVE_BFIO ) */

/* Tests mount_file_system_initialize and mount_file_system_free
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	mount_file_system_t *file_system  = NULL;
	int result                        = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases
	 */
	result = mount_file_system_initialize(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_free(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		regf_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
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
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		regf_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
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
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests all mount_file_system operations with a synthetic REGF hive
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_file_system_operations(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *regf_file        = NULL;
	libregf_file_t *retrieved_file   = NULL;
	libregf_key_t *regf_key          = NULL;
	libregf_value_t *regf_value      = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *filename     = NULL;
	system_character_t *value_name   = NULL;
	uint8_t *hive_data               = NULL;
	size_t filename_size             = 0;
	size_t hive_data_size            = 0;
	size_t value_name_size           = 0;
	uint64_t mounted_timestamp       = 0;
	int result                       = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int test_number                  = 0;
#endif

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          hive_data,
	          hive_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          regf_file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_file / get_file / get_mounted_timestamp / signal_abort
	 */
	result = mount_file_system_set_file(
	          file_system,
	          regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_file(
	          file_system,
	          &retrieved_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_key_by_path
	 */
	result = mount_file_system_get_key_by_path(
	          file_system,
	          REGF_TEST_PATH_ROOT,
	          1,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_filename_from_key
	 */
	result = mount_file_system_get_filename_from_key(
	          file_system,
	          regf_key,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 filename );

	filename = NULL;

	/* Test get_value_name_from_filename & get_value_by_filename & get_filename_from_value
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 value_name );

	value_name = NULL;

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_VALID,
	          14,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "value_name",
	 value_name );

	memory_free(
	 value_name );

	value_name = NULL;

	/* Test invalid escape sequences in get_value_name_from_filename
	 */
	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_INVALID_HEX,
	          6,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_INVALID_CHAR,
	          3,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_TRAILING,
	          2,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_SHORT_HEX,
	          4,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          REGF_TEST_ESCAPED_BAD_HEX,
	          5,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_by_filename(
	          file_system,
	          regf_key,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_filename_from_value(
	          file_system,
	          regf_value,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 filename );

	filename = NULL;

	result = libregf_value_free(
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test default unnamed value
	 */
	result = mount_file_system_get_value_by_filename(
	          file_system,
	          regf_key,
	          _SYSTEM_STRING( "(default)" ),
	          9,
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_filename_from_value(
	          file_system,
	          regf_value,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 filename );

	filename = NULL;

	result = libregf_value_free(
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_value_by_filename(
	          file_system,
	          regf_key,
	          _SYSTEM_STRING( "NoSuchVal" ),
	          9,
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_free(
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test nested key path and missing key path
	 */
	result = mount_file_system_get_key_by_path(
	          file_system,
	          REGF_TEST_PATH_SOFTWARE_CHILD,
	          15,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_key_by_path(
	          file_system,
	          REGF_TEST_PATH_NO_SUCH_KEY,
	          10,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Error cases
	 */
	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_file(
	          NULL,
	          regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file(
	          NULL,
	          &retrieved_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file(
	          file_system,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_key_by_path(
	          NULL,
	          REGF_TEST_PATH_ROOT,
	          1,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_key_by_path(
	          file_system,
	          NULL,
	          1,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_key_by_path(
	          file_system,
	          REGF_TEST_PATH_ROOT,
	          0,
	          &regf_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          NULL,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          NULL,
	          6,
	          &value_name,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          NULL,
	          &value_name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &value_name,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_value_by_filename(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &regf_value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_key(
	          NULL,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_key(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_value(
	          NULL,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_value(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
#if defined( HAVE_REGF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		regf_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_get_key_by_path(
		          file_system,
		          REGF_TEST_PATH_SOFTWARE,
		          9,
		          &regf_key,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( regf_key != NULL )
			{
				libregf_key_free(
				 &regf_key,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	regf_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_get_value_name_from_filename(
	          file_system,
	          _SYSTEM_STRING( "StrVal" ),
	          6,
	          &value_name,
	          &value_name_size,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( value_name != NULL )
		{
			memory_free(
			 value_name );

			value_name = NULL;
		}
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_free(
	          &regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( value_name != NULL )
	{
		memory_free(
		 value_name );
	}
	if( regf_value != NULL )
	{
		libregf_value_free(
		 &regf_value,
		 NULL );
	}
	if( regf_key != NULL )
	{
		libregf_key_free(
		 &regf_key,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( regf_file != NULL )
	{
		libregf_file_free(
		 &regf_file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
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
	 "mount_file_system_initialize",
	 regf_test_tools_mount_file_system_initialize );

	REGF_TEST_RUN(
	 "mount_file_system_operations",
	 regf_test_tools_mount_file_system_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
