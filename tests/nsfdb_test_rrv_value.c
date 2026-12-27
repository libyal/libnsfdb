/*
 * Library rrv_value type test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_libnsfdb.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../libnsfdb/libnsfdb_rrv_value.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_rrv_value_free function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_value_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_value_initialize(
      void )
{
	libnsfdb_rrv_value_t *rrv_value = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000000,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_value",
	 rrv_value );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_value_free(
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_value",
	 rrv_value );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_rrv_value_initialize(
	          NULL,
	          0x00000000,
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

	rrv_value = (libnsfdb_rrv_value_t *) 0x12345678UL;

	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000000,
	          &error );

	rrv_value = NULL;

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_rrv_value_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_rrv_value_initialize(
		          &rrv_value,
		          0x00000000,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( rrv_value != NULL )
			{
				libnsfdb_rrv_value_free(
				 &rrv_value,
				 NULL );
			}
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			NSFDB_TEST_ASSERT_IS_NULL(
			 "rrv_value",
			 rrv_value );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libnsfdb_rrv_value_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_rrv_value_initialize(
		          &rrv_value,
		          0x00000000,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( rrv_value != NULL )
			{
				libnsfdb_rrv_value_free(
				 &rrv_value,
				 NULL );
			}
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			NSFDB_TEST_ASSERT_IS_NULL(
			 "rrv_value",
			 rrv_value );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &rrv_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_value_clone function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_value_clone(
      void )
{
	libnsfdb_rrv_value_t *destination_rrv_value = NULL;
	libnsfdb_rrv_value_t *source_rrv_value      = NULL;
	libcerror_error_t *error                    = NULL;
	int result                                  = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_value_clone(
	          NULL,
	          NULL,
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

	/* Test cloning a NULL source RRV value
	 */
	result = libnsfdb_rrv_value_clone(
	          &destination_rrv_value,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "destination_rrv_value",
	 destination_rrv_value );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cloning an already set destination RRV value
	 */
	result = libnsfdb_rrv_value_initialize(
	          &source_rrv_value,
	          0x00000001,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_clone(
	          &source_rrv_value,
	          source_rrv_value,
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

	/* Test regular case
	 */
	destination_rrv_value = NULL;

	result = libnsfdb_rrv_value_clone(
	          &destination_rrv_value,
	          source_rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "destination_rrv_value",
	 destination_rrv_value );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_value_free(
	          &destination_rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_free(
	          &source_rrv_value,
	          &error );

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
	if( destination_rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &destination_rrv_value,
		 NULL );
	}
	if( source_rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &source_rrv_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_value_set_bucket_slot_identifier function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_value_set_bucket_slot_identifier(
      void )
{
	libnsfdb_rrv_value_t *rrv_value = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_value_set_bucket_slot_identifier(
	          NULL,
	          0x00000000,
	          0x0000,
	          0x00000000,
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

	/* Test regular case
	 */
	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000000,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_set_bucket_slot_identifier(
	          rrv_value,
	          0x00000001,
	          0x0001,
	          0x00000000,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_value_free(
	          &rrv_value,
	          &error );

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
	if( rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &rrv_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_value_set_file_position function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_value_set_file_position(
      void )
{
	libnsfdb_rrv_value_t *rrv_value = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_value_set_file_position(
	          NULL,
	          0x00000000,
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

	/* Test regular case
	 */
	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000000,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_set_file_position(
	          rrv_value,
	          0x00000001,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_value_free(
	          &rrv_value,
	          &error );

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
	if( rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &rrv_value,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_value_initialize",
	 nsfdb_test_rrv_value_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_value_free",
	 nsfdb_test_rrv_value_free );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_value_clone",
	 nsfdb_test_rrv_value_clone );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_value_set_bucket_slot_identifier",
	 nsfdb_test_rrv_value_set_bucket_slot_identifier );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_value_set_file_position",
	 nsfdb_test_rrv_value_set_file_position );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

