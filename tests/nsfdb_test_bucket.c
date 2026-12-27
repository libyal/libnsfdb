/*
 * Library bucket type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nsfdb_test_functions.h"
#include "nsfdb_test_libbfio.h"
#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_libnsfdb.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../libnsfdb/libnsfdb_bucket.h"
#include "../libnsfdb/nsfdb_bucket.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_bucket_initialize function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libnsfdb_bucket_t *bucket       = NULL;
	int result                      = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket",
	 bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_bucket_free(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket",
	 bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_bucket_initialize(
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

	bucket = (libnsfdb_bucket_t *) 0x12345678UL;

	result = libnsfdb_bucket_initialize(
	          &bucket,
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

	bucket = NULL;

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_bucket_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_bucket_initialize(
		          &bucket,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( bucket != NULL )
			{
				libnsfdb_bucket_free(
				 &bucket,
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
			 "bucket",
			 bucket );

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
		/* Test libnsfdb_bucket_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_bucket_initialize(
		          &bucket,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( bucket != NULL )
			{
				libnsfdb_bucket_free(
				 &bucket,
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
			 "bucket",
			 bucket );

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
	if( bucket != NULL )
	{
		libnsfdb_bucket_free(
		 &bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_free function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libnsfdb_bucket_free(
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

/* Tests the libnsfdb_bucket_get_number_of_slots function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_get_number_of_slots(
     void )
{
	libcerror_error_t *error   = NULL;
	libnsfdb_bucket_t *bucket  = NULL;
	uint32_t number_of_slots   = 0;
	int number_of_slots_is_set = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket",
	 bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libnsfdb_bucket_get_number_of_slots(
	          bucket,
	          &number_of_slots,
	          &error );

	NSFDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_slots_is_set = result;

	/* Test error cases
	 */
	result = libnsfdb_bucket_get_number_of_slots(
	          NULL,
	          &number_of_slots,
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

	if( number_of_slots_is_set != 0 )
	{
		result = libnsfdb_bucket_get_number_of_slots(
		          bucket,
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
	}
	/* Clean up
	 */
	result = libnsfdb_bucket_free(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket",
	 bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bucket != NULL )
	{
		libnsfdb_bucket_free(
		 &bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_slot_initialize and libnsfdb_bucket_slot_free functions
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_slot_initialize(
      void )
{
	libnsfdb_bucket_slot_t *bucket_slot = NULL;
	libcerror_error_t *error            = NULL;
	int result                          = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_bucket_slot_initialize(
	          &bucket_slot,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_slot",
	 bucket_slot );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_bucket_slot_free(
	          &bucket_slot,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket_slot",
	 bucket_slot );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_bucket_slot_initialize(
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

	bucket_slot = (libnsfdb_bucket_slot_t *) 0x12345678UL;

	result = libnsfdb_bucket_slot_initialize(
	          &bucket_slot,
	          &error );

	bucket_slot = NULL;

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnsfdb_bucket_slot_free(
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

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_bucket_slot_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_bucket_slot_initialize(
		          &bucket_slot,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( bucket_slot != NULL )
			{
				libnsfdb_bucket_slot_free(
				 &bucket_slot,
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
			 "bucket_slot",
			 bucket_slot );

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
		/* Test libnsfdb_bucket_slot_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_bucket_slot_initialize(
		          &bucket_slot,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( bucket_slot != NULL )
			{
				libnsfdb_bucket_slot_free(
				 &bucket_slot,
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
			 "bucket_slot",
			 bucket_slot );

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
	if( bucket_slot != NULL )
	{
		libnsfdb_bucket_slot_free(
		 &bucket_slot,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_index_entry_initialize and libnsfdb_bucket_index_entry_free functions
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_index_entry_initialize(
      void )
{
	libnsfdb_bucket_index_entry_t *bucket_index_entry = NULL;
	libcerror_error_t *error                          = NULL;
	int result                                        = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 1;
	int number_of_memset_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_bucket_index_entry_initialize(
	          &bucket_index_entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_index_entry",
	 bucket_index_entry );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_bucket_index_entry_free(
	          &bucket_index_entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket_index_entry",
	 bucket_index_entry );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_bucket_index_entry_initialize(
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

	bucket_index_entry = (libnsfdb_bucket_index_entry_t *) 0x12345678UL;

	result = libnsfdb_bucket_index_entry_initialize(
	          &bucket_index_entry,
	          &error );

	bucket_index_entry = NULL;

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnsfdb_bucket_index_entry_free(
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

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_bucket_index_entry_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_bucket_index_entry_initialize(
		          &bucket_index_entry,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( bucket_index_entry != NULL )
			{
				libnsfdb_bucket_index_entry_free(
				 &bucket_index_entry,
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
			 "bucket_index_entry",
			 bucket_index_entry );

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
		/* Test libnsfdb_bucket_index_entry_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_bucket_index_entry_initialize(
		          &bucket_index_entry,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( bucket_index_entry != NULL )
			{
				libnsfdb_bucket_index_entry_free(
				 &bucket_index_entry,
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
			 "bucket_index_entry",
			 bucket_index_entry );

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
	if( bucket_index_entry != NULL )
	{
		libnsfdb_bucket_index_entry_free(
		 &bucket_index_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_get_slot function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_get_slot(
      void )
{
	libnsfdb_bucket_t *bucket           = NULL;
	libnsfdb_bucket_slot_t *bucket_slot = NULL;
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = libnsfdb_bucket_get_slot(
	          NULL,
	          0,
	          &bucket_slot,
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

	/* Test retrieving a slot from a bucket without slots
	 */
	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_bucket_get_slot(
	          bucket,
	          0,
	          &bucket_slot,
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

	result = libnsfdb_bucket_get_slot(
	          bucket,
	          1,
	          &bucket_slot,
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

	result = libnsfdb_bucket_free(
	          &bucket,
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
	if( bucket != NULL )
	{
		libnsfdb_bucket_free(
		 &bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_read_index function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_read_index(
      void )
{
	uint8_t bucket_data[ 16 ];

	libcdata_array_t *bucket_index_array              = NULL;
	libnsfdb_bucket_index_entry_t *bucket_index_entry = NULL;
	libcerror_error_t *error                          = NULL;
	void *memset_result                               = NULL;
	uint16_t value_16bit                              = 0;
	int number_of_entries                             = 0;
	int result                                        = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &bucket_index_array,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_bucket_read_index(
	          NULL,
	          2,
	          bucket_data,
	          sizeof( bucket_data ),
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

	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          2,
	          NULL,
	          sizeof( bucket_data ),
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

	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          2,
	          bucket_data,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test the number of bucket slots value out of bounds
	 */
	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          8,
	          bucket_data,
	          sizeof( bucket_data ),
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

	/* Test regular case with 0 bucket slots
	 */
	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          0,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          bucket_index_array,
	          &number_of_entries,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	/* Test regular case with 2 bucket slots
	 * The bucket index is stored at the end of the bucket data as
	 * little-endian offset and size values per bucket slot
	 */
	memset_result = memory_set(
	                 bucket_data,
	                 0,
	                 sizeof( bucket_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bucket_data[ 8 ]  = 0x01;
	bucket_data[ 9 ]  = 0x02;
	bucket_data[ 10 ] = 0x03;
	bucket_data[ 11 ] = 0x04;
	bucket_data[ 12 ] = 0x05;
	bucket_data[ 13 ] = 0x06;
	bucket_data[ 14 ] = 0x07;
	bucket_data[ 15 ] = 0x08;

	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          2,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          bucket_index_array,
	          &number_of_entries,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	result = libcdata_array_get_entry_by_index(
	          bucket_index_array,
	          0,
	          (intptr_t **) &bucket_index_entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_index_entry",
	 bucket_index_entry );

	byte_stream_copy_to_uint16_little_endian(
	 &( bucket_data[ 12 ] ),
	 value_16bit );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_index_entry->offset",
	 bucket_index_entry->offset,
	 value_16bit );

	byte_stream_copy_to_uint16_little_endian(
	 &( bucket_data[ 14 ] ),
	 value_16bit );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_index_entry->size",
	 bucket_index_entry->size,
	 value_16bit );

	result = libcdata_array_get_entry_by_index(
	          bucket_index_array,
	          1,
	          (intptr_t **) &bucket_index_entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_to_uint16_little_endian(
	 &( bucket_data[ 8 ] ),
	 value_16bit );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_index_entry->offset",
	 bucket_index_entry->offset,
	 value_16bit );

	byte_stream_copy_to_uint16_little_endian(
	 &( bucket_data[ 10 ] ),
	 value_16bit );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_index_entry->size",
	 bucket_index_entry->size,
	 value_16bit );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &bucket_index_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_index_entry_free,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket_index_array",
	 bucket_index_array );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bucket_index_array != NULL )
	{
		libcdata_array_free(
		 &bucket_index_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_index_entry_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_read function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_read(
     void )
{
	uint8_t bucket_data[ 128 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libnsfdb_bucket_t *bucket           = NULL;
	libnsfdb_bucket_slot_t *bucket_slot = NULL;
	nsfdb_bucket_header_t *header       = NULL;
	void *memset_result                 = NULL;
	uint32_t number_of_slots            = 0;
	int result                          = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 6;
	int test_number                     = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 bucket_data,
	                 0,
	                 sizeof( bucket_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	header = (nsfdb_bucket_header_t *) bucket_data;

	header->signature   = 0x02;
	header->header_size = 0x42;

	byte_stream_copy_from_uint32_little_endian(
	 header->size,
	 (uint32_t) sizeof( bucket_data ) );

	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_slots,
	 (uint32_t) 2 );

	byte_stream_copy_from_uint32_little_endian(
	 header->footer_size,
	 (uint32_t) sizeof( nsfdb_bucket_footer_t ) );

	/* Slot 0: offset 66, size 8; Slot 1: offset 74, size 12
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 4 ] ),
	 (uint16_t) 66 );

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 2 ] ),
	 (uint16_t) 8 );

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 8 ] ),
	 (uint16_t) 74 );

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 6 ] ),
	 (uint16_t) 12 );

	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case with 2 slots
	 */
	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_bucket_get_number_of_slots(
	          bucket,
	          &number_of_slots,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_slots",
	 number_of_slots,
	 (uint32_t) 2 );

	result = libnsfdb_bucket_get_slot(
	          bucket,
	          1,
	          &bucket_slot,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_slot",
	 bucket_slot );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_slot->size",
	 bucket_slot->size,
	 (uint16_t) 8 );

	result = libnsfdb_bucket_get_slot(
	          bucket,
	          2,
	          &bucket_slot,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_slot",
	 bucket_slot );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "bucket_slot->size",
	 bucket_slot->size,
	 (uint16_t) 12 );

	/* Test reading into a bucket whose data is already set
	 */
	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	result = libnsfdb_bucket_free(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libnsfdb_bucket_read(
	          NULL,
	          file_io_handle,
	          0,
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

	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading past end of file
	 */
	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          (off64_t) sizeof( bucket_data ),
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

	/* Test unsupported signature
	 */
	header->signature = 0x00;

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	header->signature = 0x02;

	/* Test unsupported header size
	 */
	header->header_size = 0x10;

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	header->header_size = 0x42;

	/* Test invalid bucket size <= header size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 header->size,
	 (uint32_t) sizeof( nsfdb_bucket_header_t ) );

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	/* Test truncated bucket body
	 */
	byte_stream_copy_from_uint32_little_endian(
	 header->size,
	 (uint32_t) ( sizeof( bucket_data ) + 64 ) );

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	byte_stream_copy_from_uint32_little_endian(
	 header->size,
	 (uint32_t) sizeof( bucket_data ) );

	/* Test invalid number of slots (causes read_index failure)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_slots,
	 (uint32_t) 100 );

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_slots,
	 (uint32_t) 2 );

	/* Test out-of-bounds slot (causes read_slots failure)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 2 ] ),
	 (uint16_t) 0xffff );

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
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

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_data[ sizeof( bucket_data ) - sizeof( nsfdb_bucket_footer_t ) - 2 ] ),
	 (uint16_t) 8 );

	result = libnsfdb_bucket_free(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_bucket_read with malloc failing
		 */
		result = libnsfdb_bucket_initialize(
		          &bucket,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_bucket_read(
		          bucket,
		          file_io_handle,
		          0,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libnsfdb_bucket_free(
		          &bucket,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test libnsfdb_bucket_read with realloc failing
	 */
	result = libnsfdb_bucket_initialize(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	nsfdb_test_realloc_attempts_before_fail = 0;

	result = libnsfdb_bucket_read(
	          bucket,
	          file_io_handle,
	          0,
	          &error );

	if( nsfdb_test_realloc_attempts_before_fail != -1 )
	{
		nsfdb_test_realloc_attempts_before_fail = -1;
	}
	else
	{
		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		NSFDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = libnsfdb_bucket_free(
	          &bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bucket != NULL )
	{
		libnsfdb_bucket_free(
		 &bucket,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_bucket_read_slots function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_read_slots(
      void )
{
	uint8_t bucket_data[ 16 ];

	libcdata_array_t *bucket_index_array = NULL;
	libcdata_array_t *bucket_slots_array = NULL;
	libcerror_error_t *error             = NULL;
	void *memset_result                  = NULL;
	int number_of_entries                = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libcdata_array_initialize(
	          &bucket_index_array,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &bucket_slots_array,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libnsfdb_bucket_read_slots(
	          NULL,
	          bucket_index_array,
	          bucket_data,
	          sizeof( bucket_data ),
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

	result = libnsfdb_bucket_read_slots(
	          bucket_slots_array,
	          NULL,
	          bucket_data,
	          sizeof( bucket_data ),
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

	result = libnsfdb_bucket_read_slots(
	          bucket_slots_array,
	          bucket_index_array,
	          NULL,
	          sizeof( bucket_data ),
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

	result = libnsfdb_bucket_read_slots(
	          bucket_slots_array,
	          bucket_index_array,
	          bucket_data,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test the bucket slot value out of bounds
	 */
	memset_result = memory_set(
	                 bucket_data,
	                 0,
	                 sizeof( bucket_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bucket_data[ 14 ] = 0xff;
	bucket_data[ 15 ] = 0xff;

	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          2,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_bucket_read_slots(
	          bucket_slots_array,
	          bucket_index_array,
	          bucket_data,
	          sizeof( bucket_data ),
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
	memset_result = memory_set(
	                 bucket_data,
	                 0,
	                 sizeof( bucket_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libnsfdb_bucket_read_index(
	          bucket_index_array,
	          2,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_bucket_read_slots(
	          bucket_slots_array,
	          bucket_index_array,
	          bucket_data,
	          sizeof( bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          bucket_slots_array,
	          &number_of_entries,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &bucket_slots_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_slot_free,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &bucket_index_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_index_entry_free,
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
	if( bucket_slots_array != NULL )
	{
		libcdata_array_free(
		 &bucket_slots_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_slot_free,
		 NULL );
	}
	if( bucket_index_array != NULL )
	{
		libcdata_array_free(
		 &bucket_index_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_bucket_index_entry_free,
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
	 "libnsfdb_bucket_initialize",
	 nsfdb_test_bucket_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_free",
	 nsfdb_test_bucket_free );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_slot_initialize",
	 nsfdb_test_bucket_slot_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_index_entry_initialize",
	 nsfdb_test_bucket_index_entry_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_read",
	 nsfdb_test_bucket_read );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_read_index",
	 nsfdb_test_bucket_read_index );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_read_slots",
	 nsfdb_test_bucket_read_slots );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_get_number_of_slots",
	 nsfdb_test_bucket_get_number_of_slots );

	NSFDB_TEST_RUN(
	 "libnsfdb_bucket_get_slot",
	 nsfdb_test_bucket_get_slot );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

