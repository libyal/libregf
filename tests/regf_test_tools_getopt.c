/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_macros.h"
#include "regf_test_unused.h"

#include "../regftools/regftools_getopt.h"

/* The test options used by the tests
 */
static const regftools_option_t regf_test_tools_getopt_options[] =
{
	{ 'c', "codepage", "The ASCII codepage" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source registry file" },
	{ 'v', NULL, NULL }
};

/* Tests the regftools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = regftools_getopt_get_options_string(
	          regf_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "c:h" ),
	                  3 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = regftools_getopt_get_options_string(
	          regf_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = regftools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = regftools_getopt_get_options_string(
	          regf_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = regftools_getopt_get_options_string(
	          regf_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = regftools_getopt_get_options_string(
	          regf_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the regftools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream  = NULL;
	size_t iterator    = 0;
	size_t read_count  = 0;
	int compare_result = 0;
	int number_of_lines = 0;
	int result         = 0;

	/* Test error cases
	 */
	regftools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	regftools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	regftools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "regf_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	regftools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "regf_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	REGF_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and long unbroken word
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "regf_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	regftools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	regftools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 0,
	 "",
	 "supercalifragilisticexpialidocious",
	 34 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "regf_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "regf_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the regftools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	regftools_getopt_usage_fprint(
	 NULL,
	 "regftest",
	 "Test description",
	 regf_test_tools_getopt_options,
	 4 );

	regftools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 regf_test_tools_getopt_options,
	 4 );

	regftools_getopt_usage_fprint(
	 stdout,
	 "regftest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "regf_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	regftools_getopt_usage_fprint(
	 file_stream,
	 "regftest",
	 "Test description",
	 regf_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "regf_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	REGF_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "codepage",
	                 8 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "regf_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "regf_test_tools_getopt.log" );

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
	 "regftools_getopt_get_options_string",
	 regf_test_tools_getopt_get_options_string );

	REGF_TEST_RUN(
	 "regftools_getopt_wrapped_fprint",
	 regf_test_tools_getopt_wrapped_fprint );

	REGF_TEST_RUN(
	 "regftools_getopt_usage_fprint",
	 regf_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
