/*
 * Common output functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../nsfdbtools/nsfdbtools_output.h"

/* Tests the nsfdbtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_output_initialize(
      void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = nsfdbtools_output_initialize(
	          -1,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = nsfdbtools_output_initialize(
	          _IOFBF,
	          NULL );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nsfdbtools_output_initialize(
	          _IOLBF,
	          NULL );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nsfdbtools_output_initialize(
	          _IONBF,
	          NULL );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the nsfdbtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_output_copyright_fprint(
      void )
{
	uint8_t buffer[ 4096 ];

	FILE *stream  = NULL;
	ssize_t count = 0;

	/* Test invocation with a NULL stream
	 */
	nsfdbtools_output_copyright_fprint(
	 NULL );

	/* Test regular case
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_output_copyright_fprint(
	 stream );

	rewind(
	 stream );

	count = (ssize_t) fread(
	                   buffer,
	                   1,
	                   ( sizeof( buffer ) - 1 ),
	                   stream );

	buffer[ count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the nsfdbtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_output_version_fprint(
      void )
{
	uint8_t buffer[ 4096 ];

	FILE *stream  = NULL;
	ssize_t count = 0;

	/* Test invocation with a NULL stream or program
	 */
	nsfdbtools_output_version_fprint(
	 NULL,
	 "nsfdbinfo" );

	nsfdbtools_output_version_fprint(
	 stdout,
	 NULL );

	/* Test regular case
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_output_version_fprint(
	 stream,
	 "nsfdbinfo" );

	rewind(
	 stream );

	count = (ssize_t) fread(
	                   buffer,
	                   1,
	                   ( sizeof( buffer ) - 1 ),
	                   stream );

	buffer[ count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc NSFDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] NSFDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc NSFDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] NSFDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	NSFDB_TEST_UNREFERENCED_PARAMETER( argc )
	NSFDB_TEST_UNREFERENCED_PARAMETER( argv )

	NSFDB_TEST_RUN(
	 "nsfdbtools_output_initialize",
	 nsfdb_test_tools_output_initialize );

	NSFDB_TEST_RUN(
	 "nsfdbtools_output_copyright_fprint",
	 nsfdb_test_tools_output_copyright_fprint );

	NSFDB_TEST_RUN(
	 "nsfdbtools_output_version_fprint",
	 nsfdb_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
