/*
 * Tools mount_file_entry type test program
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

#include "../regftools/mount_file_entry.h"
#include "../regftools/mount_file_system.h"

#if !defined( LIBREGF_HAVE_BFIO )

LIBREGF_EXTERN \
int libregf_file_open_file_io_handle(
     libregf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libregf_error_t **error );

#endif /* !defined( LIBREGF_HAVE_BFIO ) */

/* Tests mount_file_entry_initialize and mount_file_entry_free
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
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

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	file_entry = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          (size_t) SSIZE_MAX,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Test" ),
	          4,
	          MOUNT_FILE_ENTRY_TYPE_UNKNOWN,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "Test" ),
		          4,
		          MOUNT_FILE_ENTRY_TYPE_KEY,
		          NULL,
		          NULL,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "Test" ),
		          4,
		          MOUNT_FILE_ENTRY_TYPE_KEY,
		          NULL,
		          NULL,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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

	result = mount_file_system_free(
	          &file_system,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Exercises getters and read operations on a single mount_file_entry
 * Returns 1 if successful or 0 if not
 */
static int regf_test_tools_mount_file_entry_exercise(
            mount_file_entry_t *file_entry )
{
	uint8_t read_buffer[ 64 ];
	system_character_t name_buffer[ 256 ];

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *parent_entry = NULL;
	size64_t entry_size              = 0;
	size_t name_size                 = 0;
	ssize_t read_count               = 0;
	uint64_t timestamp               = 0;
	uint16_t file_mode               = 0;
	int sub_count                    = 0;
	int result                       = 0;

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          file_entry,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          file_entry,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name_size(
	          file_entry,
	          &name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name(
	          file_entry,
	          name_buffer,
	          256,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_size(
	          file_entry,
	          &entry_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &sub_count,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( ( file_entry->type == MOUNT_FILE_ENTRY_TYPE_VALUE )
	 || ( file_entry->type == MOUNT_FILE_ENTRY_TYPE_CLASS_NAME ) )
	{
#if defined( HAVE_REGF_TEST_MEMORY )
		if( entry_size > 0 )
		{
			regf_test_malloc_attempts_before_fail = 0;

			read_count = mount_file_entry_read_buffer_at_offset(
			              file_entry,
			              read_buffer,
			              64,
			              0,
			              &error );

			if( regf_test_malloc_attempts_before_fail != -1 )
			{
				regf_test_malloc_attempts_before_fail = -1;
			}
			else
			{
				REGF_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) -1 );

				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
			}
		}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

		read_count = mount_file_entry_read_buffer_at_offset(
		              file_entry,
		              read_buffer,
		              64,
		              0,
		              &error );

		REGF_TEST_ASSERT_NOT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		if( entry_size > 2 )
		{
			read_count = mount_file_entry_read_buffer_at_offset(
			              file_entry,
			              read_buffer,
			              2,
			              0,
			              &error );

			REGF_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 2 );
		}
		/* Read past end of data -> 0
		 */
		read_count = mount_file_entry_read_buffer_at_offset(
		              file_entry,
		              read_buffer,
		              64,
		              (off64_t) entry_size + 100,
		              &error );

		REGF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );
	}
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

/* Tests mount_file_entry across KEY, VALUES, VALUE, and CLASS_NAME entries
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_file_entry_operations(
     void )
{
	uint8_t read_buffer[ 16 ];
	system_character_t name_buffer[ 16 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libregf_file_t *regf_file         = NULL;
	libregf_key_t *root_key           = NULL;
	mount_file_entry_t *key_entry     = NULL;
	mount_file_entry_t *sub_entry     = NULL;
	mount_file_entry_t *val_sub_entry = NULL;
	mount_file_system_t *file_system  = NULL;
	uint8_t *hive_data                = NULL;
	size64_t entry_size               = 0;
	size_t hive_data_size             = 0;
	size_t name_size                  = 0;
	ssize_t read_count                = 0;
	uint64_t timestamp                = 0;
	uint16_t file_mode                = 0;
	int sub_index                     = 0;
	int sub_count                     = 0;
	int val_index                     = 0;
	int val_count                     = 0;
	int result                        = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int test_number                   = 0;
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

	result = mount_file_system_set_file(
	          file_system,
	          regf_file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_get_root_key(
	          regf_file,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Create Root KEY entry (takes ownership of root_key)
	 */
	result = mount_file_entry_initialize(
	          &key_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          MOUNT_FILE_ENTRY_TYPE_KEY,
	          root_key,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_key = NULL;

	result = regf_test_tools_mount_file_entry_exercise(
	          key_entry );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Iterate over all sub entries of Root: Software, System, (classname), (values)
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          key_entry,
	          &sub_count,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "sub_count",
	 sub_count,
	 4 );

	for( sub_index = 0;
	     sub_index < sub_count;
	     sub_index++ )
	{
		result = mount_file_entry_get_sub_file_entry_by_index(
		          key_entry,
		          sub_index,
		          &sub_entry,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = regf_test_tools_mount_file_entry_exercise(
		          sub_entry );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( sub_entry->type == MOUNT_FILE_ENTRY_TYPE_VALUES )
		{
			/* Exercise all 10 value sub entries
			 */
			result = mount_file_entry_get_number_of_sub_file_entries(
			          sub_entry,
			          &val_count,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			for( val_index = 0;
			     val_index < val_count;
			     val_index++ )
			{
				result = mount_file_entry_get_sub_file_entry_by_index(
				          sub_entry,
				          val_index,
				          &val_sub_entry,
				          &error );

				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = regf_test_tools_mount_file_entry_exercise(
				          val_sub_entry );

				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = mount_file_entry_free(
				          &val_sub_entry,
				          &error );

				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
		if( sub_entry->type == MOUNT_FILE_ENTRY_TYPE_VALUES )
		{
			/* VALUES sub-entry borrows parent regf_key; clear before free
			 */
			sub_entry->regf_key = NULL;
		}
		result = mount_file_entry_free(
		          &sub_entry,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases on getters and read_buffer_at_offset
	 */
	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &sub_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          NULL,
	          name_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          key_entry,
	          NULL,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          key_entry,
	          name_buffer,
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &sub_count,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_entry,
	          -1,
	          &sub_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_entry,
	          999,
	          &sub_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          key_entry,
	          0,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          NULL,
	          &entry_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          key_entry,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              16,
	              0,
	              &error );

	REGF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              key_entry,
	              NULL,
	              16,
	              0,
	              &error );

	REGF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              key_entry,
	              read_buffer,
	              16,
	              -1,
	              &error );

	REGF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              key_entry,
	              read_buffer,
	              16,
	              0,
	              &error );

	REGF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
#if defined( HAVE_REGF_TEST_MEMORY )
	for( sub_index = 0;
	     sub_index < sub_count;
	     sub_index++ )
	{
		for( test_number = 0;
		     test_number < 8;
		     test_number++ )
		{
			regf_test_malloc_attempts_before_fail = test_number;

			result = mount_file_entry_get_sub_file_entry_by_index(
			          key_entry,
			          sub_index,
			          &sub_entry,
			          &error );

			if( regf_test_malloc_attempts_before_fail != -1 )
			{
				regf_test_malloc_attempts_before_fail = -1;

				if( sub_entry != NULL )
				{
					if( sub_entry->type == MOUNT_FILE_ENTRY_TYPE_VALUES )
					{
						sub_entry->regf_key = NULL;
					}
					mount_file_entry_free(
					 &sub_entry,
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
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	result = mount_file_entry_free(
	          &key_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
		REGF_TEST_FPRINT_ERROR(
		 error );

		libcerror_error_free(
		 &error );
	}
	if( val_sub_entry != NULL )
	{
		mount_file_entry_free(
		 &val_sub_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( key_entry != NULL )
	{
		mount_file_entry_free(
		 &key_entry,
		 NULL );
	}
	if( root_key != NULL )
	{
		libregf_key_free(
		 &root_key,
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
	 "mount_file_entry_initialize",
	 regf_test_tools_mount_file_entry_initialize );

	REGF_TEST_RUN(
	 "mount_file_entry_operations",
	 regf_test_tools_mount_file_entry_operations );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
