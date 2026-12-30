/*
 * Tools mount_handle type test program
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
#include "regf_test_libcerror.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../regftools/mount_file_entry.h"
#include "../regftools/mount_handle.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define REGF_TEST_PATH_ROOT			_SYSTEM_STRING( "\\" )
#define REGF_TEST_PATH_SOFTWARE_TRAILING	_SYSTEM_STRING( "\\Software\\" )
#define REGF_TEST_PATH_VALUES			_SYSTEM_STRING( "\\(values)" )
#define REGF_TEST_PATH_STR_VAL			_SYSTEM_STRING( "\\(values)\\StrVal" )
#define REGF_TEST_PATH_CLASSNAME		_SYSTEM_STRING( "\\(classname)" )
#define REGF_TEST_PATH_NON_EXISTENT		_SYSTEM_STRING( "\\NonExistent" )
#define REGF_TEST_PATH_NON_EXISTENT_VAL		_SYSTEM_STRING( "\\(values)\\NonExistentVal" )
#else
#define REGF_TEST_PATH_ROOT			_SYSTEM_STRING( "/" )
#define REGF_TEST_PATH_SOFTWARE_TRAILING	_SYSTEM_STRING( "/Software/" )
#define REGF_TEST_PATH_VALUES			_SYSTEM_STRING( "/(values)" )
#define REGF_TEST_PATH_STR_VAL			_SYSTEM_STRING( "/(values)/StrVal" )
#define REGF_TEST_PATH_CLASSNAME		_SYSTEM_STRING( "/(classname)" )
#define REGF_TEST_PATH_NON_EXISTENT		_SYSTEM_STRING( "/NonExistent" )
#define REGF_TEST_PATH_NON_EXISTENT_VAL		_SYSTEM_STRING( "/(values)/NonExistentVal" )
#endif /* defined( WINAPI ) || defined( __MINGW32__ ) */

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
		REGF_TEST_FPRINT_ERROR(
		 error );

		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_handle_free(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		REGF_TEST_FPRINT_ERROR(
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests mount_handle operations with a synthetic REGF hive
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_handle_with_input(
     void )
{
	libcerror_error_t *error         = NULL;
	libregf_key_t *borrowed_key      = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_handle_t *mount_handle     = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	int result                       = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_mount_hive.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	hive_data = NULL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_ascii_codepage
	 */
	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "regf_test_mount_hive.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_mount_file.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open synthetic hive
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "regf_test_mount_hive.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_entry_by_path: root, key, trailing slash, (values), value, (classname), missing
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_ROOT,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_SOFTWARE_TRAILING,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_VALUES,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_STR_VAL,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	borrowed_key = file_entry->regf_key;

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( borrowed_key != NULL )
	{
		libregf_key_free(
		 &borrowed_key,
		 NULL );
	}
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_CLASSNAME,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	borrowed_key = file_entry->regf_key;

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( borrowed_key != NULL )
	{
		libregf_key_free(
		 &borrowed_key,
		 NULL );
	}
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_NON_EXISTENT,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          REGF_TEST_PATH_NON_EXISTENT_VAL,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases on get_file_entry_by_path and close
	 */
	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          REGF_TEST_PATH_ROOT,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "regf_test_mount_hive.dat" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		REGF_TEST_FPRINT_ERROR(
		 error );

		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( borrowed_key != NULL )
	{
		libregf_key_free(
		 &borrowed_key,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_mount_hive.dat" );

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
	 "mount_handle_initialize",
	 regf_test_tools_mount_handle_initialize );

	REGF_TEST_RUN(
	 "mount_handle_free",
	 regf_test_tools_mount_handle_free );

	REGF_TEST_RUN(
	 "mount_handle_with_input",
	 regf_test_tools_mount_handle_with_input );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
