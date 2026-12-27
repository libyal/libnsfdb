/*
 * Library rrv_bucket type test program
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

#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_libnsfdb.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../libnsfdb/libnsfdb_checksum.h"
#include "../libnsfdb/libnsfdb_rrv_bucket.h"
#include "../libnsfdb/nsfdb_rrv_bucket.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_rrv_bucket_initialize function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libnsfdb_rrv_bucket_t *rrv_bucket = NULL;
	int result                        = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_bucket",
	 rrv_bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_bucket",
	 rrv_bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_initialize(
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

	rrv_bucket = (libnsfdb_rrv_bucket_t *) 0x12345678UL;

	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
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

	rrv_bucket = NULL;

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_rrv_bucket_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_rrv_bucket_initialize(
		          &rrv_bucket,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( rrv_bucket != NULL )
			{
				libnsfdb_rrv_bucket_free(
				 &rrv_bucket,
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
			 "rrv_bucket",
			 rrv_bucket );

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
		/* Test libnsfdb_rrv_bucket_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_rrv_bucket_initialize(
		          &rrv_bucket,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( rrv_bucket != NULL )
			{
				libnsfdb_rrv_bucket_free(
				 &rrv_bucket,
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
			 "rrv_bucket",
			 rrv_bucket );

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
	if( rrv_bucket != NULL )
	{
		libnsfdb_rrv_bucket_free(
		 &rrv_bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_bucket_free function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_free(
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

/* Tests the libnsfdb_rrv_bucket_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_get_number_of_values(
     void )
{
	libcerror_error_t *error          = NULL;
	libnsfdb_rrv_bucket_t *rrv_bucket = NULL;
	int number_of_values              = 0;
	int number_of_values_is_set       = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_bucket",
	 rrv_bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libnsfdb_rrv_bucket_get_number_of_values(
	          rrv_bucket,
	          &number_of_values,
	          &error );

	NSFDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_values_is_set = result;

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_get_number_of_values(
	          NULL,
	          &number_of_values,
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

	if( number_of_values_is_set != 0 )
	{
		result = libnsfdb_rrv_bucket_get_number_of_values(
		          rrv_bucket,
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
	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_bucket",
	 rrv_bucket );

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
	if( rrv_bucket != NULL )
	{
		libnsfdb_rrv_bucket_free(
		 &rrv_bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_bucket_get_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_get_value_by_index(
      void )
{
	libnsfdb_rrv_bucket_t *rrv_bucket = NULL;
	libnsfdb_rrv_value_t *rrv_value   = NULL;
	libcerror_error_t *error          = NULL;
	int result                        = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_get_value_by_index(
	          NULL,
	          0,
	          &rrv_value,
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

	result = libnsfdb_rrv_bucket_get_value_by_index(
	          NULL,
	          0,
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

	/* Test retrieving a value from a bucket without values
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_bucket_get_value_by_index(
	          rrv_bucket,
	          0,
	          &rrv_value,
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

	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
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
	if( rrv_bucket != NULL )
	{
		libnsfdb_rrv_bucket_free(
		 &rrv_bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_bucket_read function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_read(
     void )
{
	uint8_t rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) + 32 ];

	libcerror_error_t *error          = NULL;
	libnsfdb_rrv_bucket_t *rrv_bucket = NULL;
	libnsfdb_rrv_value_t *rrv_value   = NULL;
	nsfdb_rrv_bucket_header_t *header = NULL;
	void *memset_result               = NULL;
	uint32_t checksum_value           = 0;
	int number_of_values              = 0;
	int result                        = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 4;
	int test_number                   = 0;
#endif

	/* Initialize test
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_bucket",
	 rrv_bucket );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 rrv_bucket_data,
	                 0,
	                 sizeof( rrv_bucket_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_read(
	          NULL,
	          rrv_bucket_data,
	          sizeof( rrv_bucket_data ),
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

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          NULL,
	          sizeof( rrv_bucket_data ),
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

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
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

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( nsfdb_rrv_bucket_header_t ) - 1,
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
	header = (nsfdb_rrv_bucket_header_t *) rrv_bucket_data;

	header->signature   = 0x00;
	header->header_size = 0x20;

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( rrv_bucket_data ),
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

	/* Test unsupported header size
	 */
	header->signature   = 0x06;
	header->header_size = 0x10;

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( rrv_bucket_data ),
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

	/* Test non-aligned entry data size
	 */
	header->header_size = 0x20;

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( nsfdb_rrv_bucket_header_t ) + 4,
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

	/* Test regular cases with 4 entries:
	 * 0: empty (0)
	 * 1: file position entry (0x00000100)
	 * 2: BSID entry (bucket 1, slot 2, nonsum 3)
	 * 3: deleted BSID entry (0x80ffffff)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 header->initial_rrv_identifier,
	 0x00000100UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) + 8 ] ),
	 0x00000100UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) + 16 ] ),
	 0x80000001UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) + 20 ] ),
	 (uint32_t) ( ( 3UL << 11 ) | 2UL ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) + 24 ] ),
	 0x80ffffffUL );

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          &( rrv_bucket_data[ sizeof( nsfdb_rrv_bucket_header_t ) ] ),
	          32,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 header->checksum,
	 checksum_value );

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( rrv_bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_bucket_get_number_of_values(
	          rrv_bucket,
	          &number_of_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 1 );

	result = libnsfdb_rrv_bucket_get_value_by_index(
	          rrv_bucket,
	          0,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_value",
	 rrv_value );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "rrv_value->rrv_identifier",
	 rrv_value->rrv_identifier,
	 (uint32_t) 0x00000108UL );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "rrv_value->bucket_index",
	 rrv_value->bucket_index,
	 (uint32_t) 1 );

	NSFDB_TEST_ASSERT_EQUAL_UINT16(
	 "rrv_value->slot_index",
	 rrv_value->slot_index,
	 (uint16_t) 2 );

	rrv_value = NULL;

	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          rrv_bucket,
	          0x00000108UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_value",
	 rrv_value );

	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          rrv_bucket,
	          0x00000999UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_value",
	 rrv_value );

	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          rrv_bucket,
	          0x00000108UL,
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

	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test checksum mismatch handling
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 header->checksum,
	 checksum_value ^ 0xffffffffUL );

	result = libnsfdb_rrv_bucket_read(
	          rrv_bucket,
	          rrv_bucket_data,
	          sizeof( rrv_bucket_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_NSFDB_TEST_MEMORY )

	byte_stream_copy_from_uint32_little_endian(
	 header->checksum,
	 checksum_value );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_rrv_bucket_read with malloc failing
		 */
		result = libnsfdb_rrv_bucket_initialize(
		          &rrv_bucket,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_rrv_bucket_read(
		          rrv_bucket,
		          rrv_bucket_data,
		          sizeof( rrv_bucket_data ),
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
		result = libnsfdb_rrv_bucket_free(
		          &rrv_bucket,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( rrv_bucket != NULL )
	{
		libnsfdb_rrv_bucket_free(
		 &rrv_bucket,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_rrv_bucket_get_value_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_rrv_bucket_get_value_by_identifier(
      void )
{
	libnsfdb_rrv_bucket_t *rrv_bucket = NULL;
	libnsfdb_rrv_value_t *rrv_value   = NULL;
	libcerror_error_t *error          = NULL;
	int result                        = 0;

	/* Test error cases
	 */
	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          NULL,
	          0x00000000,
	          &rrv_value,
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

	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          NULL,
	          0x00000000,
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

	/* Test retrieving a value by identifier from a bucket without values
	 */
	result = libnsfdb_rrv_bucket_initialize(
	          &rrv_bucket,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_bucket_get_value_by_identifier(
	          rrv_bucket,
	          0x00000000,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_value",
	 rrv_value );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_bucket_free(
	          &rrv_bucket,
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
	if( rrv_bucket != NULL )
	{
		libnsfdb_rrv_bucket_free(
		 &rrv_bucket,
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
	 "libnsfdb_rrv_bucket_initialize",
	 nsfdb_test_rrv_bucket_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_bucket_free",
	 nsfdb_test_rrv_bucket_free );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_bucket_read",
	 nsfdb_test_rrv_bucket_read );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_bucket_get_number_of_values",
	 nsfdb_test_rrv_bucket_get_number_of_values );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_bucket_get_value_by_index",
	 nsfdb_test_rrv_bucket_get_value_by_index );

	NSFDB_TEST_RUN(
	 "libnsfdb_rrv_bucket_get_value_by_identifier",
	 nsfdb_test_rrv_bucket_get_value_by_identifier );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

