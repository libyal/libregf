/*
 * Tools signal functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_function_hooks.h"
#include "regf_test_libcerror.h"
#include "regf_test_macros.h"
#include "regf_test_unused.h"

#include "../regftools/regftools_signal.h"

void regf_test_tools_signal_handler_function(
      regftools_signal_t signal REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the regftools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = regftools_signal_handler(
	          CTRL_C_EVENT );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = regftools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the regftools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = regftools_signal_attach(
	          regf_test_tools_signal_handler_function,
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
	result = regftools_signal_attach(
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

#if !defined( WINAPI ) && defined( REGF_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	regf_test_signal_attempts_before_fail = 0;

	result = regftools_signal_attach(
	          regf_test_tools_signal_handler_function,
	          &error );

	if( regf_test_signal_attempts_before_fail != -1 )
	{
		regf_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( REGF_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the regftools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = regftools_signal_detach(
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( REGF_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	regf_test_signal_attempts_before_fail = 0;

	result = regftools_signal_detach(
	          &error );

	if( regf_test_signal_attempts_before_fail != -1 )
	{
		regf_test_signal_attempts_before_fail = -1;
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
	/* Restore default signal handler
	 */
	result = regftools_signal_detach(
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( REGF_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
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

#if defined( WINAPI )

	REGF_TEST_RUN(
	 "regftools_signal_handler",
	 regf_test_tools_signal_handler )

#endif /* defined( WINAPI ) */

	REGF_TEST_RUN(
	 "regftools_signal_attach",
	 regf_test_tools_signal_attach )

	REGF_TEST_RUN(
	 "regftools_signal_detach",
	 regf_test_tools_signal_detach )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
