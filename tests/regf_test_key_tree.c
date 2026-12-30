/*
 * Library key_tree functions test program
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

#include "../libregf/libregf_file.h"
#include "../libregf/libregf_hive_bins_list.h"
#include "../libregf/libregf_io_handle.h"
#include "../libregf/libregf_key.h"
#include "../libregf/libregf_key_tree.h"

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_key_tree_get_sub_key_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_tree_get_sub_key_by_utf8_path(
     void )
{
	uint8_t utf8_empty[ 1 ]    = { 0 };
	uint8_t utf8_root[ 2 ]     = { '\\', 0 };
	uint8_t utf8_path1[ 15 ]   = "Software\\Child";
	uint8_t utf8_path2[ 16 ]   = "\\System\\LeafKey";
	uint8_t utf8_missing[ 12 ] = "NonExistent";
	uint8_t utf8_double[ 11 ]  = "Software\\\\";
	uint8_t utf8_invalid[ 2 ]  = { 0xff, 0xfe };

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libregf_file_t *file                     = NULL;
	libregf_internal_file_t *internal_file   = NULL;
	libregf_key_t *sub_key                   = NULL;
	uint8_t *hive_data                       = NULL;
	size_t hive_data_size                    = 0;
	int result                               = 0;

	/* Initialize test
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

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	/* Test empty path (returns current key)
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_empty,
	          0,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_key",
	 sub_key );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test single leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_root,
	          1,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_key",
	 sub_key );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test multi-segment path without leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path1,
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_key",
	 sub_key );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test multi-segment path with leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path2,
	          15,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_key",
	 sub_key );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-existent path
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_missing,
	          11,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "sub_key",
	 sub_key );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test empty path segment (double separator)
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_double,
	          10,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "sub_key",
	 sub_key );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          NULL,
	          14,
	          &sub_key,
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

	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path1,
	          (size_t) SSIZE_MAX + 1,
	          &sub_key,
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

	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path1,
	          14,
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

	sub_key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path1,
	          14,
	          &sub_key,
	          &error );

	sub_key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid UTF-8 byte sequence
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_invalid,
	          2,
	          &sub_key,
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

	/* Test invalid key offset
	 */
	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0xffffffffUL,
	          utf8_path1,
	          14,
	          &sub_key,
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

#if defined( HAVE_REGF_TEST_MEMORY )

	/* Test with malloc failing in libregf_key_item_initialize
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_path1,
	          14,
	          &sub_key,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( sub_key != NULL )
		{
			libregf_key_free(
			 &sub_key,
			 NULL );
		}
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
	/* Test with malloc failing in libregf_key_initialize
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_key_tree_get_sub_key_by_utf8_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf8_empty,
	          0,
	          &sub_key,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( sub_key != NULL )
		{
			libregf_key_free(
			 &sub_key,
			 NULL );
		}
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
	if( sub_key != NULL )
	{
		libregf_key_free(
		 &sub_key,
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

/* Tests the libregf_key_tree_get_sub_key_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_key_tree_get_sub_key_by_utf16_path(
     void )
{
	uint16_t utf16_empty[ 1 ]    = { 0 };
	uint16_t utf16_root[ 2 ]     = { '\\', 0 };
	uint16_t utf16_path1[ 15 ]   = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', 'C', 'h', 'i', 'l', 'd', 0 };
	uint16_t utf16_path2[ 16 ]   = { '\\', 'S', 'y', 's', 't', 'e', 'm', '\\', 'L', 'e', 'a', 'f', 'K', 'e', 'y', 0 };
	uint16_t utf16_missing[ 12 ] = { 'N', 'o', 'n', 'E', 'x', 'i', 's', 't', 'e', 'n', 't', 0 };
	uint16_t utf16_double[ 11 ]  = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', '\\', 0 };
	uint16_t utf16_invalid[ 2 ]  = { 0xd800, 0x0041 };

	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libregf_file_t *file                   = NULL;
	libregf_internal_file_t *internal_file = NULL;
	libregf_key_t *sub_key                 = NULL;
	uint8_t *hive_data                     = NULL;
	size_t hive_data_size                  = 0;
	int result                             = 0;

	/* Initialize test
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

	/* Test empty path
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_empty,
	          0,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_key",
	 sub_key );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test single leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_root,
	          1,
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

	/* Test multi-segment path without leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path1,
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

	/* Test multi-segment path with leading separator
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path2,
	          15,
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

	/* Test non-existent path
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_missing,
	          11,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "sub_key",
	 sub_key );

	/* Test empty path segment
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_double,
	          10,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          NULL,
	          14,
	          &sub_key,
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

	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path1,
	          (size_t) SSIZE_MAX + 1,
	          &sub_key,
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

	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path1,
	          14,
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

	sub_key = (libregf_key_t *) 0x12345678UL;

	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path1,
	          14,
	          &sub_key,
	          &error );

	sub_key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid UTF-16 unpaired surrogate
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_invalid,
	          2,
	          &sub_key,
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

	/* Test invalid key offset
	 */
	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0xffffffffUL,
	          utf16_path1,
	          14,
	          &sub_key,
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

#if defined( HAVE_REGF_TEST_MEMORY )

	/* Test with malloc failing in libregf_key_item_initialize
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_path1,
	          14,
	          &sub_key,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( sub_key != NULL )
		{
			libregf_key_free(
			 &sub_key,
			 NULL );
		}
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
	/* Test with malloc failing in libregf_key_initialize
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_key_tree_get_sub_key_by_utf16_path(
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file->hive_bins_list,
	          0x0020,
	          utf16_empty,
	          0,
	          &sub_key,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		if( sub_key != NULL )
		{
			libregf_key_free(
			 &sub_key,
			 NULL );
		}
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
	if( sub_key != NULL )
	{
		libregf_key_free(
		 &sub_key,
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
	 "libregf_key_tree_get_sub_key_by_utf8_path",
	 regf_test_key_tree_get_sub_key_by_utf8_path );

	REGF_TEST_RUN(
	 "libregf_key_tree_get_sub_key_by_utf16_path",
	 regf_test_key_tree_get_sub_key_by_utf16_path );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
