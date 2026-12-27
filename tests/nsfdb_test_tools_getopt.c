/*
 * Getopt functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../nsfdbtools/nsfdbtools_getopt.h"

/* Tests the nsfdbtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_getopt_get_options_string(
      void )
{
	system_character_t options_string[ 32 ];
	const nsfdbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 'o', "option", "an option with an argument" },
		{ 0, "source", "the source file" },
	};

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          ( sizeof( options_string ) / sizeof( options_string[ 0 ] ) ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	NSFDB_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 5 );

	result = memory_compare(
	          options_string,
	          _SYSTEM_STRING( "hvVo:" ),
	          (size_t) 5 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = nsfdbtools_getopt_get_options_string(
	          NULL,
	          5,
	          options_string,
	          ( sizeof( options_string ) / sizeof( options_string[ 0 ] ) ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          NULL,
	          ( sizeof( options_string ) / sizeof( options_string[ 0 ] ) ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test the options string buffer size boundaries
	 */
	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          0 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          4 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          5 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = nsfdbtools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          6 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test without options
	 */
	result = nsfdbtools_getopt_get_options_string(
	          options,
	          0,
	          options_string,
	          ( sizeof( options_string ) / sizeof( options_string[ 0 ] ) ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the nsfdbtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_getopt_wrapped_fprint(
      void )
{
	uint8_t buffer[ 4096 ];

	const char *text   = "This is a longer text that will be wrapped over multiple lines "
	                     "because the maximum line length is limited and the words cannot "
	                     "fit on a single line.";
	FILE *stream       = NULL;
	size_t text_length = 0;
	ssize_t read_count = 0;

	/* Test invocation with a NULL stream
	 */
	nsfdbtools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 text,
	 0 );

	/* Test invocation with an invalid maximum line length
	 */
	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 text,
	 0 );

	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 -1,
	 0,
	 "",
	 text,
	 0 );

	/* Test invocation with an invalid start line index
	 */
	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 80,
	 -1,
	 "",
	 text,
	 0 );

	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 80,
	 80,
	 "",
	 text,
	 0 );

	/* Test invocation with a NULL text or indentation
	 */
	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 80,
	 0,
	 "",
	 NULL,
	 0 );

	nsfdbtools_getopt_wrapped_fprint(
	 stdout,
	 80,
	 0,
	 NULL,
	 text,
	 0 );

	/* Test regular wrapped output
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	text_length = narrow_string_length(
	               text );

	nsfdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	rewind(
	 stream );

	read_count = (ssize_t) fread(
	                        buffer,
	                        1,
	                        ( sizeof( buffer ) - 1 ),
	                        stream );

	buffer[ read_count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	fclose(
	 stream );

	/* Test output wrapping of a text without spaces
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "",
	 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
	 64 );

	rewind(
	 stream );

	read_count = (ssize_t) fread(
	                        buffer,
	                        1,
	                        ( sizeof( buffer ) - 1 ),
	                        stream );

	buffer[ read_count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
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

/* Tests the nsfdbtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_getopt_usage_fprint(
      void )
{
	uint8_t buffer[ 4096 ];
	const nsfdbtools_option_t options[ ] = {
		{ 'a', "argument_one_long_name", "first long option with argument" },
		{ 'b', "argument_two_long_name", "second long option with argument" },
		{ 'c', "argument_three_long_name", "third long option with argument" },
		{ 'd', "argument_four_long_name", "fourth long option with argument" },
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 0, "source", "the source file" },
	};

	const char *description = "Use nsfdbinfo to determine information about a "
	                          "Notes Storage Facility (NSF) database file.";
	FILE *stream            = NULL;
	ssize_t read_count      = 0;

	/* Test invocation with a NULL stream, program or options
	 */
	nsfdbtools_getopt_usage_fprint(
	 NULL,
	 "nsfdbinfo",
	 description,
	 options,
	 4 );

	nsfdbtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 description,
	 options,
	 4 );

	nsfdbtools_getopt_usage_fprint(
	 stdout,
	 "nsfdbinfo",
	 NULL,
	 NULL,
	 4 );

	/* Test regular usage output
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_getopt_usage_fprint(
	 stream,
	 "nsfdbinfo",
	 description,
	 options,
	 8 );

	rewind(
	 stream );

	read_count = (ssize_t) fread(
	                        buffer,
	                        1,
	                        ( sizeof( buffer ) - 1 ),
	                        stream );

	buffer[ read_count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	fclose(
	 stream );

	/* Test usage output without a description
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_getopt_usage_fprint(
	 stream,
	 "nsfdbinfo",
	 NULL,
	 options,
	 8 );

	rewind(
	 stream );

	read_count = (ssize_t) fread(
	                        buffer,
	                        1,
	                        ( sizeof( buffer ) - 1 ),
	                        stream );

	buffer[ read_count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	fclose(
	 stream );

	/* Test usage output without options
	 */
	stream = tmpfile();

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	if( stream == NULL )
	{
		goto on_error;
	}
	nsfdbtools_getopt_usage_fprint(
	 stream,
	 "nsfdbinfo",
	 description,
	 options,
	 0 );

	rewind(
	 stream );

	read_count = (ssize_t) fread(
	                        buffer,
	                        1,
	                        ( sizeof( buffer ) - 1 ),
	                        stream );

	buffer[ read_count ] = 0;

	NSFDB_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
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

#if !defined( HAVE_GETOPT )

/* Tests the nsfdbtools_getopt function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_tools_getopt(
      void )
{
	const system_character_t *argument_values[ ] = {
		_SYSTEM_STRING( "nsfdbinfo" ),
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-z" ),
	};
	system_integer_t option = 0;

	/* Test regular cases
	 */
	optind = 1;

	option = nsfdbtools_getopt(
	          3,
	          (system_character_t * const *) argument_values,
	          _SYSTEM_STRING( "h" ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'h' );

	option = nsfdbtools_getopt(
	          3,
	          (system_character_t * const *) argument_values,
	          _SYSTEM_STRING( "h" ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) '?' );

	option = nsfdbtools_getopt(
	          3,
	          (system_character_t * const *) argument_values,
	          _SYSTEM_STRING( "h" ) );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) -1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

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
	 "nsfdbtools_getopt_get_options_string",
	 nsfdb_test_tools_getopt_get_options_string );

	NSFDB_TEST_RUN(
	 "nsfdbtools_getopt_wrapped_fprint",
	 nsfdb_test_tools_getopt_wrapped_fprint );

	NSFDB_TEST_RUN(
	 "nsfdbtools_getopt_usage_fprint",
	 nsfdb_test_tools_getopt_usage_fprint );

#if !defined( HAVE_GETOPT )
	NSFDB_TEST_RUN(
	 "nsfdbtools_getopt",
	 nsfdb_test_tools_getopt );
#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
