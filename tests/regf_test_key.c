/*
 * Library key type test program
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

#include "../libregf/libregf_definitions.h"
#include "../libregf/libregf_file.h"
#include "../libregf/libregf_io_handle.h"
#include "../libregf/libregf_key.h"

#if !defined( LIBREGF_HAVE_BFIO )

LIBREGF_EXTERN \
int libregf_file_open_file_io_handle(
     libregf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libregf_error_t **error );

#endif /* !defined( LIBREGF_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_initialize(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libregf_file_t *file                   = NULL;
	libregf_internal_file_t *internal_file = NULL;
	libregf_key_t *key                     = NULL;
	uint8_t *hive_data                     = NULL;
	size_t hive_data_size                  = 0;
	int result                             = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 1;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Initialize synthetic hive
	 */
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
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libregf_internal_file_t *) file;

	/* Test regular cases
	 */
	result = libregf_key_initialize(
	          &key,
	          internal_file->io_handle,
	          file_io_handle,
	          0x0020,
	          internal_file->hive_bins_list,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_key_initialize(
	          NULL,
	          internal_file->io_handle,
	          file_io_handle,
	          0x0020,
	          internal_file->hive_bins_list,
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

	key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_initialize(
	          &key,
	          internal_file->io_handle,
	          file_io_handle,
	          0x0020,
	          internal_file->hive_bins_list,
	          &error );

	key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_key_initialize(
	          &key,
	          NULL,
	          file_io_handle,
	          0x0020,
	          internal_file->hive_bins_list,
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

	result = libregf_key_initialize(
	          &key,
	          internal_file->io_handle,
	          NULL,
	          0x0020,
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

		result = libregf_key_initialize(
		          &key,
		          internal_file->io_handle,
		          file_io_handle,
		          0x0020,
		          internal_file->hive_bins_list,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( key != NULL )
			{
				libregf_key_free(
				 &key,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			REGF_TEST_ASSERT_IS_NULL(
			 "key",
			 key );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		regf_test_memset_attempts_before_fail = test_number;

		result = libregf_key_initialize(
		          &key,
		          internal_file->io_handle,
		          file_io_handle,
		          0x0020,
		          internal_file->hive_bins_list,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( key != NULL )
			{
				libregf_key_free(
				 &key,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			REGF_TEST_ASSERT_IS_NULL(
			 "key",
			 key );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_free(
	          &file,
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
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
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

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

/* Tests the libregf_key_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libregf_key_free(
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests libregf_key_is_corrupted and libregf_key_get_offset
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_is_corrupted_and_offset(
     libregf_key_t *key )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_key_is_corrupted(
	          key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_get_offset(
	          key,
	          &offset,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4132 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_key_is_corrupted(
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

	result = libregf_key_get_offset(
	          NULL,
	          &offset,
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

	result = libregf_key_get_offset(
	          key,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_key name and class name getter functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_get_names(
     libregf_key_t *root_key,
     libregf_key_t *system_key,
     libregf_key_t *child_key )
{
	uint8_t name_buffer[ 64 ];
	uint8_t utf8_buffer[ 64 ];
	uint16_t utf16_buffer[ 64 ];

	libcerror_error_t *error = NULL;
	size_t size              = 0;
	int result               = 0;

	/* Test name getters on ASCII key ("Root")
	 */
	result = libregf_key_get_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 4 );

	result = libregf_key_get_name(
	          root_key,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf8_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 5 );

	result = libregf_key_get_utf8_name(
	          root_key,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf16_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 5 );

	result = libregf_key_get_utf16_name(
	          root_key,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test name getters on UTF-16 key ("System")
	 */
	result = libregf_key_get_name_size(
	          system_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_name(
	          system_key,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf8_name_size(
	          system_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf8_name(
	          system_key,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf16_name_size(
	          system_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf16_name(
	          system_key,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test class name getters on Root ("RootClass")
	 */
	result = libregf_key_get_class_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 18 );

	result = libregf_key_get_class_name(
	          root_key,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf8_class_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 10 );

	result = libregf_key_get_utf8_class_name(
	          root_key,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_utf16_class_name_size(
	          root_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 10 );

	result = libregf_key_get_utf16_class_name(
	          root_key,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test class name getters on Child (no class name -> 0)
	 */
	result = libregf_key_get_class_name_size(
	          child_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_class_name(
	          child_key,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_utf8_class_name_size(
	          child_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_utf8_class_name(
	          child_key,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_utf16_class_name_size(
	          child_key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_utf16_class_name(
	          child_key,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libregf_key_get_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_name(
	          NULL,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_name(
	          root_key,
	          NULL,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_name(
	          root_key,
	          name_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name(
	          NULL,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name(
	          root_key,
	          utf8_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name(
	          root_key,
	          utf16_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_class_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_class_name(
	          NULL,
	          name_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_class_name(
	          root_key,
	          name_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name(
	          NULL,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name(
	          root_key,
	          utf8_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name(
	          NULL,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name(
	          root_key,
	          utf16_buffer,
	          1,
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
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests last written time and security descriptor getters
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_get_metadata(
     libregf_key_t *key )
{
	uint8_t security_descriptor[ 64 ];

	libcerror_error_t *error        = NULL;
	size_t security_descriptor_size = 0;
	uint64_t filetime               = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libregf_key_get_last_written_time(
	          key,
	          &filetime,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT64(
	 "filetime",
	 filetime,
	 (uint64_t) 0x01d0000000000000ULL );

	result = libregf_key_get_security_descriptor_size(
	          key,
	          &security_descriptor_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "security_descriptor_size",
	 security_descriptor_size,
	 (size_t) 20 );

	result = libregf_key_get_security_descriptor(
	          key,
	          security_descriptor,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libregf_key_get_last_written_time(
	          NULL,
	          &filetime,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_last_written_time(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_security_descriptor_size(
	          NULL,
	          &security_descriptor_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_security_descriptor_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_security_descriptor(
	          NULL,
	          security_descriptor,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_security_descriptor(
	          key,
	          NULL,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_security_descriptor(
	          key,
	          security_descriptor,
	          4,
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
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests value and sub-key lookup functions on libregf_key_t
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_values_and_sub_keys(
     libregf_key_t *key )
{
	uint8_t utf8_val_name[ 7 ]     = "StrVal";
	uint8_t utf8_val_miss[ 8 ]     = "NoValue";
	uint8_t utf8_key_name[ 9 ]     = "Software";
	uint8_t utf8_key_miss[ 6 ]     = "NoKey";
	uint8_t utf8_sub_path[ 15 ]    = "Software\\Child";
	uint16_t utf16_val_name[ 7 ]   = { 'S', 't', 'r', 'V', 'a', 'l', 0 };
	uint16_t utf16_val_miss[ 8 ]   = { 'N', 'o', 'V', 'a', 'l', 'u', 'e', 0 };
	uint16_t utf16_key_name[ 9 ]   = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };
	uint16_t utf16_key_miss[ 6 ]   = { 'N', 'o', 'K', 'e', 'y', 0 };
	uint16_t utf16_invalid[ 2 ]    = { 0xd800, 0x0041 };
	uint16_t utf16_sub_path[ 15 ]  = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', 'C', 'h', 'i', 'l', 'd', 0 };

	libcerror_error_t *error = NULL;
	libregf_key_t *sub_key   = NULL;
	libregf_value_t *value   = NULL;
	int number_of_sub_keys   = 0;
	int number_of_values     = 0;
	int result               = 0;

	/* Test number of values and value retrieval
	 */
	result = libregf_key_get_number_of_values(
	          key,
	          &number_of_values,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 10 );

	result = libregf_key_get_value_by_index(
	          key,
	          0,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test deprecated libregf_key_get_value alias
	 */
#if defined( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
	result = libregf_key_get_value(
	          key,
	          1,
	          &value,
	          &error );
#if defined( __GNUC__ )
#pragma GCC diagnostic pop
#endif

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_value_by_utf8_name: named, default, missing
	 */
	result = libregf_key_get_value_by_utf8_name(
	          key,
	          utf8_val_name,
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          NULL,
	          0,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          utf8_val_miss,
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_value_by_utf16_name: named, default, missing
	 */
	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_val_name,
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          NULL,
	          0,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_val_miss,
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test number of sub keys and sub key retrieval
	 */
	result = libregf_key_get_number_of_sub_keys(
	          key,
	          &number_of_sub_keys,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_keys",
	 number_of_sub_keys,
	 2 );

	result = libregf_key_get_sub_key_by_index(
	          key,
	          0,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
	result = libregf_key_get_sub_key(
	          key,
	          1,
	          &sub_key,
	          &error );
#if defined( __GNUC__ )
#pragma GCC diagnostic pop
#endif

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_sub_key_by_utf8_name & utf8_path
	 */
	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          utf8_key_name,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          utf8_key_miss,
	          5,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_sub_key_by_utf8_path(
	          key,
	          utf8_sub_path,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_sub_key_by_utf16_name & utf16_path
	 */
	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_key_name,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_key_miss,
	          5,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_sub_key_by_utf16_path(
	          key,
	          utf16_sub_path,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libregf_key_get_number_of_values(
	          NULL,
	          &number_of_values,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_index(
	          NULL,
	          0,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_index(
	          key,
	          -1,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_index(
	          key,
	          0,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf8_name(
	          NULL,
	          utf8_val_name,
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          utf8_val_name,
	          (size_t) SSIZE_MAX + 1,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          utf8_val_name,
	          6,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf16_name(
	          NULL,
	          utf16_val_name,
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_val_name,
	          (size_t) SSIZE_MAX + 1,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_val_name,
	          6,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_number_of_sub_keys(
	          NULL,
	          &number_of_sub_keys,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_index(
	          NULL,
	          0,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_index(
	          key,
	          -1,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_index(
	          key,
	          0,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          NULL,
	          utf8_key_name,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          NULL,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          utf8_key_name,
	          (size_t) SSIZE_MAX + 1,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          utf8_key_name,
	          8,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_path(
	          NULL,
	          utf8_sub_path,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          NULL,
	          utf16_key_name,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          NULL,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_key_name,
	          (size_t) SSIZE_MAX + 1,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_key_name,
	          8,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_path(
	          NULL,
	          utf16_sub_path,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Additional error cases: NULL output pointers, out-of-range indices,
	 * already-set outputs, and invalid UTF-8/UTF-16 sequences
	 */
	result = libregf_key_get_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_class_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name_size(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_number_of_values(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_number_of_sub_keys(
	          key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_index(
	          key,
	          999,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	value = (libregf_value_t *) 0x12345678UL;

	result = libregf_key_get_value_by_index(
	          key,
	          0,
	          &value,
	          &error );

	value = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	value = (libregf_value_t *) 0x12345678UL;

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          utf8_val_name,
	          6,
	          &value,
	          &error );

	value = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	value = (libregf_value_t *) 0x12345678UL;

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_val_name,
	          6,
	          &value,
	          &error );

	value = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_index(
	          key,
	          999,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_get_sub_key_by_index(
	          key,
	          0,
	          &sub_key,
	          &error );

	sub_key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          utf8_key_name,
	          8,
	          &sub_key,
	          &error );

	sub_key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	sub_key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_key_name,
	          8,
	          &sub_key,
	          &error );

	sub_key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          (uint8_t *) "\xff\xfe",
	          2,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_invalid,
	          2,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_path(
	          key,
	          NULL,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_path(
	          key,
	          NULL,
	          14,
	          &sub_key,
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
		libcerror_error_free(
		 &error );
	}
	if( sub_key != NULL )
	{
		libregf_key_free(
		 &sub_key,
		 NULL );
	}
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests internal missing-member error cases on libregf_key_t
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_internal_errors(
     libregf_key_t *key )
{
	uint8_t byte_buffer[ 16 ];
	uint16_t utf16_buffer[ 16 ];
	uint16_t utf16_software[ 9 ] = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };

	libcerror_error_t *error                = NULL;
	libregf_internal_key_t *internal_key    = NULL;
	libregf_io_handle_t *saved_io_handle    = NULL;
	libregf_key_t *sub_key                  = NULL;
	libregf_value_t *value                  = NULL;
	off64_t offset                          = 0;
	size_t size                             = 0;
	int count                               = 0;
	int result                              = 0;

	internal_key            = (libregf_internal_key_t *) key;
	saved_io_handle         = internal_key->io_handle;
	internal_key->io_handle = NULL;

	result = libregf_key_get_offset(
	          key,
	          &offset,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name_size(
	          key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_name(
	          key,
	          byte_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name_size(
	          key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_name(
	          key,
	          utf16_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name_size(
	          key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf8_class_name(
	          key,
	          byte_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name_size(
	          key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_utf16_class_name(
	          key,
	          utf16_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          (uint8_t *) "StrVal",
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_value_by_utf16_name(
	          key,
	          utf16_buffer,
	          0,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_index(
	          key,
	          0,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_name(
	          key,
	          (uint8_t *) "Software",
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_name(
	          key,
	          utf16_software,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf8_path(
	          key,
	          (uint8_t *) "Software",
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_key_get_sub_key_by_utf16_path(
	          key,
	          utf16_software,
	          8,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_key->io_handle = saved_io_handle;
	(void) count;

	return( 1 );

on_error:
	if( saved_io_handle != NULL )
	{
		internal_key->io_handle = saved_io_handle;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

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
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *child_key         = NULL;
	libregf_key_t *root_key          = NULL;
	libregf_key_t *system_key        = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	int result                       = 0;

	REGF_TEST_UNREFERENCED_PARAMETER( argc )
	REGF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_key_initialize",
	 regf_test_key_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	REGF_TEST_RUN(
	 "libregf_key_free",
	 regf_test_key_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Open synthetic hive for key tests
	 */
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
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_get_root_key(
	          file,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf8_name(
	          root_key,
	          (uint8_t *) "System",
	          6,
	          &system_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf8_path(
	          root_key,
	          (uint8_t *) "Software\\Child",
	          14,
	          &child_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_RUN_WITH_ARGS(
	 "libregf_key_is_corrupted_and_offset",
	 regf_test_key_is_corrupted_and_offset,
	 root_key );

	REGF_TEST_RUN_WITH_ARGS(
	 "libregf_key_get_names",
	 regf_test_key_get_names,
	 root_key,
	 system_key,
	 child_key );

	REGF_TEST_RUN_WITH_ARGS(
	 "libregf_key_get_metadata",
	 regf_test_key_get_metadata,
	 root_key );

	REGF_TEST_RUN_WITH_ARGS(
	 "libregf_key_values_and_sub_keys",
	 regf_test_key_values_and_sub_keys,
	 root_key );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN_WITH_ARGS(
	 "libregf_key_internal_errors",
	 regf_test_key_internal_errors,
	 root_key );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libregf_key_free(
	          &child_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &system_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_free(
	          &file,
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

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( child_key != NULL )
	{
		libregf_key_free(
		 &child_key,
		 NULL );
	}
	if( system_key != NULL )
	{
		libregf_key_free(
		 &system_key,
		 NULL );
	}
	if( root_key != NULL )
	{
		libregf_key_free(
		 &root_key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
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
	return( EXIT_FAILURE );
}
