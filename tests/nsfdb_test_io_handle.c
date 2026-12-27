/*
 * Library io_handle type test program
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

#include "../libnsfdb/libnsfdb_checksum.h"
#include "../libnsfdb/libnsfdb_definitions.h"
#include "../libnsfdb/libnsfdb_io_handle.h"
#include "../libnsfdb/libnsfdb_rrv_bucket_descriptor.h"
#include "../libnsfdb/nsfdb_bucket.h"
#include "../libnsfdb/nsfdb_bucket_descriptor_block.h"
#include "../libnsfdb/nsfdb_database_header.h"
#include "../libnsfdb/nsfdb_file_header.h"
#include "../libnsfdb/nsfdb_rrv_bucket.h"
#include "../libnsfdb/nsfdb_superblock.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libnsfdb_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_io_handle_free(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_io_handle_initialize(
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

	io_handle = (libnsfdb_io_handle_t *) 0x12345678UL;

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libnsfdb_io_handle_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_io_handle_initialize(
		          &io_handle,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libnsfdb_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libnsfdb_io_handle_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_io_handle_initialize(
		          &io_handle,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libnsfdb_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libnsfdb_io_handle_free(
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

/* Tests the libnsfdb_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_clear(
     void )
{
	libcerror_error_t *error        = NULL;
	libnsfdb_io_handle_t *io_handle = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libnsfdb_io_handle_clear(
	          io_handle,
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
	result = libnsfdb_io_handle_clear(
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

	/* Test libnsfdb_io_handle_clear with memset failing
	 */
	nsfdb_test_memset_attempts_before_fail = 0;

	result = libnsfdb_io_handle_clear(
	          io_handle,
	          &error );

	if( nsfdb_test_memset_attempts_before_fail != -1 )
	{
		nsfdb_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libnsfdb_io_handle_free(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_io_handle_read_file_header function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_read_file_header(
     void )
{
	uint8_t file_header_data[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libnsfdb_io_handle_t *io_handle  = NULL;
	void *memset_result              = NULL;
	uint32_t database_header_size    = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 file_header_data,
	                 0,
	                 sizeof( file_header_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_header_data[ 0 ] = 0x1a;
	file_header_data[ 1 ] = 0x00;

	byte_stream_copy_from_uint32_little_endian(
	 &( file_header_data[ 2 ] ),
	 (uint32_t) 1024 );

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_header_data,
	          sizeof( file_header_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libnsfdb_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &database_header_size,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "database_header_size",
	 database_header_size,
	 (uint32_t) 1024 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_io_handle_read_file_header(
	          NULL,
	          file_io_handle,
	          &database_header_size,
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

	result = libnsfdb_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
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

	result = libnsfdb_io_handle_read_file_header(
	          io_handle,
	          NULL,
	          &database_header_size,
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

	/* Test unsupported file signature
	 */
	file_header_data[ 0 ] = 0x00;

	result = libnsfdb_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &database_header_size,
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

	/* Clean up
	 */
	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_io_handle_read_database_header function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_read_database_header(
     void )
{
	uint8_t header_data[ 1030 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libnsfdb_io_handle_t *io_handle               = NULL;
	nsfdb_database_information_t *database_info   = NULL;
	void *memset_result                           = NULL;
	off64_t bucket_descriptor_block1_offset       = 0;
	off64_t bucket_descriptor_block2_offset       = 0;
	off64_t data_rrv_bucket_offset                = 0;
	off64_t non_data_rrv_bucket_offset            = 0;
	off64_t superblock1_offset                    = 0;
	off64_t superblock2_offset                    = 0;
	off64_t superblock3_offset                    = 0;
	off64_t superblock4_offset                    = 0;
	uint32_t bucket_descriptor_block1_size        = 0;
	uint32_t bucket_descriptor_block2_size        = 0;
	uint32_t superblock1_size                     = 0;
	uint32_t superblock2_size                     = 0;
	uint32_t superblock3_size                     = 0;
	uint32_t superblock4_size                     = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 header_data,
	                 0,
	                 sizeof( header_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	database_info = (nsfdb_database_information_t *) &( header_data[ 6 ] );

	byte_stream_copy_from_uint32_little_endian(
	 database_info->format_version,
	 (uint32_t) 0x0000002bUL );

	byte_stream_copy_from_uint16_little_endian(
	 database_info->rrv_bucket_size,
	 (uint16_t) 64 );

	byte_stream_copy_from_uint32_little_endian(
	 database_info->file_size,
	 (uint32_t) 16 );

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          header_data,
	          sizeof( header_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: NULL arguments
	 */
	result = libnsfdb_io_handle_read_database_header(
	          NULL,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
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

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          NULL,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          NULL,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          NULL,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          NULL,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          NULL,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          NULL,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          NULL,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          NULL,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          NULL,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          NULL,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          NULL,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          NULL,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          NULL,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported database header size
	 */
	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          512,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test missing file size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 database_info->file_size,
	 (uint32_t) 0 );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	byte_stream_copy_from_uint32_little_endian(
	 database_info->file_size,
	 (uint32_t) 16 );

	result = libnsfdb_io_handle_read_database_header(
	          io_handle,
	          file_io_handle,
	          1024,
	          &superblock1_offset,
	          &superblock1_size,
	          &superblock2_offset,
	          &superblock2_size,
	          &superblock3_offset,
	          &superblock3_size,
	          &superblock4_offset,
	          &superblock4_size,
	          &bucket_descriptor_block1_offset,
	          &bucket_descriptor_block1_size,
	          &bucket_descriptor_block2_offset,
	          &bucket_descriptor_block2_size,
	          &non_data_rrv_bucket_offset,
	          &data_rrv_bucket_offset,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle->rrv_bucket_vector",
	 io_handle->rrv_bucket_vector );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle->rrv_bucket_cache",
	 io_handle->rrv_bucket_cache );

	/* Test libnsfdb_io_handle_clear with vector and cache initialized
	 */
	result = libnsfdb_io_handle_clear(
	          io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_io_handle_read_superblock and
 * libnsfdb_io_handle_read_bucket_descriptor_block functions
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_read_superblock_and_bdb(
     void )
{
	uint8_t block_data[ 256 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libnsfdb_io_handle_t *io_handle             = NULL;
	nsfdb_bucket_descriptor_block_header_t *bdb = NULL;
	nsfdb_superblock_header_t *superblock       = NULL;
	void *memset_result                         = NULL;
	uint32_t checksum_value                     = 0;
	int result                                  = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 block_data,
	                 0,
	                 sizeof( block_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          block_data,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test superblock error cases
	 */
	result = libnsfdb_io_handle_read_superblock(
	          NULL,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported superblock signature
	 */
	result = libnsfdb_io_handle_read_superblock(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid superblock signature, out-of-bounds stored size
	 */
	superblock = (nsfdb_superblock_header_t *) block_data;

	byte_stream_copy_from_uint16_little_endian(
	 superblock->signature,
	 (uint16_t) 0x0128 );

	byte_stream_copy_from_uint32_little_endian(
	 superblock->size,
	 (uint32_t) 4 );

	result = libnsfdb_io_handle_read_superblock(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test BDB error cases
	 */
	memset_result = memory_set(
	                 block_data,
	                 0,
	                 sizeof( block_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libnsfdb_io_handle_read_bucket_descriptor_block(
	          NULL,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Unsupported BDB signature
	 */
	result = libnsfdb_io_handle_read_bucket_descriptor_block(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid BDB signature, unsupported version
	 */
	bdb = (nsfdb_bucket_descriptor_block_header_t *) block_data;

	byte_stream_copy_from_uint16_little_endian(
	 bdb->signature,
	 (uint16_t) 0x0044 );

	byte_stream_copy_from_uint16_little_endian(
	 bdb->version,
	 (uint16_t) 0x0099 );

	result = libnsfdb_io_handle_read_bucket_descriptor_block(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid BDB signature and version, checksum mismatch
	 */
	byte_stream_copy_from_uint16_little_endian(
	 bdb->version,
	 (uint16_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 bdb->checksum,
	 (uint32_t) 0xdeadbeefUL );

	result = libnsfdb_io_handle_read_bucket_descriptor_block(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Valid BDB checksum, out-of-bounds stored size
	 */
	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          block_data,
	          sizeof( nsfdb_bucket_descriptor_block_header_t ) - 12,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 bdb->checksum,
	 checksum_value );

	result = libnsfdb_io_handle_read_bucket_descriptor_block(
	          io_handle,
	          file_io_handle,
	          0,
	          sizeof( block_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_io_handle_read_bucket, libnsfdb_io_handle_read_rrv_bucket,
 * libnsfdb_io_handle_get_number_of_rrv_values,
 * libnsfdb_io_handle_get_rrv_value_by_index and
 * libnsfdb_io_handle_get_rrv_value_by_identifier functions
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_io_handle_rrv_values(
     void )
{
	uint8_t storage_data[ 256 ];

	libbfio_handle_t *file_io_handle                        = NULL;
	libcerror_error_t *error                                = NULL;
	libnsfdb_io_handle_t *io_handle                         = NULL;
	libnsfdb_rrv_bucket_descriptor_t *rrv_bucket_descriptor = NULL;
	libnsfdb_rrv_value_t *rrv_value                         = NULL;
	nsfdb_rrv_bucket_header_t *rrv_header                   = NULL;
	void *memset_result                                     = NULL;
	uint32_t checksum_value                                 = 0;
	int entry_index                                         = 0;
	int number_of_rrv_values                                = 0;
	int result                                              = 0;
	int segment_index                                       = 0;

	/* Initialize test with two 64-byte RRV buckets:
	 * Bucket 0 (NON_DATA) at offset 0: initial RRV 0x100, 1 BSID entry at 0x100
	 * Bucket 1 (DATA) at offset 64: initial RRV 0x200, 1 BSID entry at 0x200
	 */
	memset_result = memory_set(
	                 storage_data,
	                 0,
	                 sizeof( storage_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Bucket 0 at offset 0 (size 64 = 32 header + 32 entries)
	 */
	rrv_header = (nsfdb_rrv_bucket_header_t *) storage_data;

	rrv_header->signature   = 0x06;
	rrv_header->header_size = 0x20;

	byte_stream_copy_from_uint32_little_endian(
	 rrv_header->initial_rrv_identifier,
	 (uint32_t) 0x00000100UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( storage_data[ 32 ] ),
	 (uint32_t) 0x80000001UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( storage_data[ 36 ] ),
	 (uint32_t) 1 );

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          &( storage_data[ 32 ] ),
	          32,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 rrv_header->checksum,
	 checksum_value );

	/* Bucket 1 at offset 64 (size 64 = 32 header + 32 entries)
	 */
	rrv_header = (nsfdb_rrv_bucket_header_t *) &( storage_data[ 64 ] );

	rrv_header->signature   = 0x06;
	rrv_header->header_size = 0x20;

	byte_stream_copy_from_uint32_little_endian(
	 rrv_header->initial_rrv_identifier,
	 (uint32_t) 0x00000200UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( storage_data[ 96 ] ),
	 (uint32_t) 0x80000002UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( storage_data[ 100 ] ),
	 (uint32_t) 1 );

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          &( storage_data[ 96 ] ),
	          32,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 rrv_header->checksum,
	 checksum_value );

	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          storage_data,
	          sizeof( storage_data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->rrv_bucket_size = 64;
	io_handle->file_size       = sizeof( storage_data );

	result = libfdata_vector_initialize(
	          &( io_handle->rrv_bucket_vector ),
	          io_handle->rrv_bucket_size,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libnsfdb_io_handle_read_rrv_bucket,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_append_segment(
	          io_handle->rrv_bucket_vector,
	          &segment_index,
	          0,
	          0,
	          io_handle->file_size,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &( io_handle->rrv_bucket_cache ),
	          4,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on libnsfdb_io_handle_read_rrv_bucket and read_bucket
	 */
	result = libnsfdb_io_handle_read_rrv_bucket(
	          NULL,
	          file_io_handle,
	          io_handle->rrv_bucket_vector,
	          io_handle->rrv_bucket_cache,
	          0,
	          0,
	          0,
	          64,
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_rrv_bucket(
	          io_handle,
	          file_io_handle,
	          io_handle->rrv_bucket_vector,
	          io_handle->rrv_bucket_cache,
	          0,
	          0,
	          -1,
	          64,
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_rrv_bucket(
	          io_handle,
	          file_io_handle,
	          io_handle->rrv_bucket_vector,
	          io_handle->rrv_bucket_cache,
	          0,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_rrv_bucket(
	          io_handle,
	          file_io_handle,
	          io_handle->rrv_bucket_vector,
	          io_handle->rrv_bucket_cache,
	          0,
	          0,
	          0,
	          32,
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_read_bucket(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          -1,
	          64,
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases when descriptor array is empty
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0x00000100UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Append 2 RRV bucket descriptors (NON_DATA at 0, DATA at 64)
	 */
	result = libnsfdb_rrv_bucket_descriptor_initialize(
	          &rrv_bucket_descriptor,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	rrv_bucket_descriptor->type                   = LIBNSFDB_RRV_BUCKET_TYPE_NON_DATA;
	rrv_bucket_descriptor->initial_rrv_identifier = 0x00000100UL;
	rrv_bucket_descriptor->file_offset            = 0;

	result = libcdata_array_append_entry(
	          io_handle->rrv_bucket_descriptors,
	          &entry_index,
	          (intptr_t *) rrv_bucket_descriptor,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	rrv_bucket_descriptor = NULL;

	result = libnsfdb_rrv_bucket_descriptor_initialize(
	          &rrv_bucket_descriptor,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	rrv_bucket_descriptor->type                   = LIBNSFDB_RRV_BUCKET_TYPE_DATA;
	rrv_bucket_descriptor->initial_rrv_identifier = 0x00000200UL;
	rrv_bucket_descriptor->file_offset            = 64;

	result = libcdata_array_append_entry(
	          io_handle->rrv_bucket_descriptors,
	          &entry_index,
	          (intptr_t *) rrv_bucket_descriptor,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	rrv_bucket_descriptor = NULL;

	/* Test get_number_of_rrv_values error & regular cases
	 */
	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          NULL,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          &number_of_rrv_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          io_handle,
	          file_io_handle,
	          0xff,
	          &number_of_rrv_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          &number_of_rrv_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_rrv_values",
	 number_of_rrv_values,
	 2 );

	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_DATA,
	          &number_of_rrv_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_rrv_values",
	 number_of_rrv_values,
	 1 );

	result = libnsfdb_io_handle_get_number_of_rrv_values(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_NON_DATA,
	          &number_of_rrv_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_rrv_values",
	 number_of_rrv_values,
	 1 );

	/* Test get_rrv_value_by_index error & regular cases
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_index(
	          NULL,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_rrv_value_by_index(
	          io_handle,
	          file_io_handle,
	          0xff,
	          0,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_rrv_value_by_index(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          -1,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_rrv_value_by_index(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          99,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_rrv_value_by_index(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          1,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "rrv_value->rrv_identifier",
	 rrv_value->rrv_identifier,
	 (uint32_t) 0x00000200UL );

	/* Test get_rrv_value_by_identifier error & regular cases
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          NULL,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0x00000100UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          0xff,
	          0x00000100UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Identifier smaller than first descriptor (missing last descriptor)
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0x00000050UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exact match on initial_rrv_identifier
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0x00000100UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "rrv_value",
	 rrv_value );

	/* Between descriptor 0 (0x100) and descriptor 1 (0x200) -> not found (0)
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_ALL,
	          0x00000104UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "rrv_value",
	 rrv_value );

	/* Beyond last descriptor (0x200) -> searches last descriptor -> not found (0)
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_DATA,
	          0x00000204UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Exact match with NON_DATA filter
	 */
	result = libnsfdb_io_handle_get_rrv_value_by_identifier(
	          io_handle,
	          file_io_handle,
	          LIBNSFDB_NOTE_TYPE_NON_DATA,
	          0x00000100UL,
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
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
	if( rrv_bucket_descriptor != NULL )
	{
		libnsfdb_rrv_bucket_descriptor_free(
		 &rrv_bucket_descriptor,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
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
	 "libnsfdb_io_handle_initialize",
	 nsfdb_test_io_handle_initialize );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_free",
	 nsfdb_test_io_handle_free );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_clear",
	 nsfdb_test_io_handle_clear );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_read_file_header",
	 nsfdb_test_io_handle_read_file_header );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_read_database_header",
	 nsfdb_test_io_handle_read_database_header );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_read_superblock_and_bdb",
	 nsfdb_test_io_handle_read_superblock_and_bdb );

	NSFDB_TEST_RUN(
	 "libnsfdb_io_handle_rrv_values",
	 nsfdb_test_io_handle_rrv_values );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}

