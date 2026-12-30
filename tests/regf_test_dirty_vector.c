/*
 * Library dirty_vector type test program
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

#include "regf_test_functions.h"
#include "regf_test_libbfio.h"
#include "regf_test_libcerror.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../libregf/libregf_dirty_vector.h"

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_dirty_vector_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_dirty_vector_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libregf_dirty_vector_t *dirty_vector = NULL;
	int result                           = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Test regular cases
	 */
	result = libregf_dirty_vector_initialize(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_dirty_vector_free(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_dirty_vector_initialize(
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

	dirty_vector = (libregf_dirty_vector_t *) 0x12345678UL;

	result = libregf_dirty_vector_initialize(
	          &dirty_vector,
	          &error );

	dirty_vector = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libregf_dirty_vector_initialize with malloc failing
		 */
		regf_test_malloc_attempts_before_fail = test_number;

		result = libregf_dirty_vector_initialize(
		          &dirty_vector,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( dirty_vector != NULL )
			{
				libregf_dirty_vector_free(
				 &dirty_vector,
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
			 "dirty_vector",
			 dirty_vector );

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
		/* Test libregf_dirty_vector_initialize with memset failing
		 */
		regf_test_memset_attempts_before_fail = test_number;

		result = libregf_dirty_vector_initialize(
		          &dirty_vector,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( dirty_vector != NULL )
			{
				libregf_dirty_vector_free(
				 &dirty_vector,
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
			 "dirty_vector",
			 dirty_vector );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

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
	if( dirty_vector != NULL )
	{
		libregf_dirty_vector_free(
		 &dirty_vector,
		 NULL );
	}
	return( 0 );
}

/* Tests the libregf_dirty_vector_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_dirty_vector_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libregf_dirty_vector_free(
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

/* Tests the libregf_dirty_vector_read_data function
 * Returns 1 if successful or 0 if not
 */
int regf_test_dirty_vector_read_data(
     void )
{
	uint8_t dirty_vector_data[ 512 ];

	libcerror_error_t *error             = NULL;
	libregf_dirty_vector_t *dirty_vector = NULL;
	void *memset_result                  = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 dirty_vector_data,
	                 0,
	                 512 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	dirty_vector_data[ 0 ] = 'D';
	dirty_vector_data[ 1 ] = 'I';
	dirty_vector_data[ 2 ] = 'R';
	dirty_vector_data[ 3 ] = 'T';

	result = libregf_dirty_vector_initialize(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          dirty_vector_data,
	          512,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_dirty_vector_read_data(
	          NULL,
	          dirty_vector_data,
	          512,
	          1,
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

	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          NULL,
	          512,
	          1,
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

	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          dirty_vector_data,
	          3,
	          1,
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

	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          dirty_vector_data,
	          (size_t) SSIZE_MAX + 1,
	          1,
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

	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          dirty_vector_data,
	          512,
	          513,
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

	/* Test error case where signature is invalid
	 */
	dirty_vector_data[ 0 ] = 0xff;

	result = libregf_dirty_vector_read_data(
	          dirty_vector,
	          dirty_vector_data,
	          512,
	          1,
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

	/* Clean up
	 */
	result = libregf_dirty_vector_free(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( dirty_vector != NULL )
	{
		libregf_dirty_vector_free(
		 &dirty_vector,
		 NULL );
	}
	return( 0 );
}

/* Tests the libregf_dirty_vector_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int regf_test_dirty_vector_read_file_io_handle(
     void )
{
	uint8_t dirty_vector_data[ 1024 ];

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libregf_dirty_vector_t *dirty_vector = NULL;
	void *memset_result                  = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 dirty_vector_data,
	                 0,
	                 1024 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	dirty_vector_data[ 512 ] = 'D';
	dirty_vector_data[ 513 ] = 'I';
	dirty_vector_data[ 514 ] = 'R';
	dirty_vector_data[ 515 ] = 'T';

	result = libregf_dirty_vector_initialize(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          dirty_vector_data,
	          1024,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (aligned and unaligned hive_bins_size)
	 */
	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          file_io_handle,
	          512,
	          4096,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          file_io_handle,
	          512,
	          4100,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_dirty_vector_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          512,
	          4096,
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

	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          NULL,
	          512,
	          4096,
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

	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          file_io_handle,
	          -1,
	          4096,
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

	/* Test invalid signature in file_io_handle
	 */
	dirty_vector_data[ 512 ] = 'X';

	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          file_io_handle,
	          512,
	          4096,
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

	dirty_vector_data[ 512 ] = 'D';

#if defined( HAVE_REGF_TEST_MEMORY )

	/* Test libregf_dirty_vector_read_file_io_handle with malloc failing
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_dirty_vector_read_file_io_handle(
	          dirty_vector,
	          file_io_handle,
	          512,
	          4096,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_dirty_vector_free(
	          &dirty_vector,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "dirty_vector",
	 dirty_vector );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( dirty_vector != NULL )
	{
		libregf_dirty_vector_free(
		 &dirty_vector,
		 NULL );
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
	REGF_TEST_UNREFERENCED_PARAMETER( argc )
	REGF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_dirty_vector_initialize",
	 regf_test_dirty_vector_initialize );

	REGF_TEST_RUN(
	 "libregf_dirty_vector_free",
	 regf_test_dirty_vector_free );

	REGF_TEST_RUN(
	 "libregf_dirty_vector_read_data",
	 regf_test_dirty_vector_read_data );

	REGF_TEST_RUN(
	 "libregf_dirty_vector_read_file_io_handle",
	 regf_test_dirty_vector_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
