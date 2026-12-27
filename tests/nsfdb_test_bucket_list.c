/*
 * Library bucket list test program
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
#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_libnsfdb.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#include "../libnsfdb/libnsfdb_bucket.h"
#include "../libnsfdb/libnsfdb_bucket_list.h"
#include "../libnsfdb/libnsfdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* The size of a single bucket used by the test data
 */
#define NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE		128

/* Tests the libnsfdb_bucket_list_get_bucket_by_index function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_bucket_list_get_bucket_by_index(
     void )
{
	uint8_t data[ 2 * NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfcache_cache_t *bucket_cache  = NULL;
	libfdata_list_t *bucket_list     = NULL;
	libnsfdb_bucket_t *bucket        = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	if( memory_set(
	     data,
	     0,
	     sizeof( data ) ) == NULL )
	{
		goto on_error;
	}
	result = nsfdb_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( data ),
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

	result = libfcache_cache_initialize(
	          &bucket_cache,
	          3,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_cache",
	 bucket_cache );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &bucket_list,
	          NULL,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libnsfdb_io_handle_read_bucket,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "bucket_list",
	 bucket_list );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_resize(
	          bucket_list,
	          2,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_set_element_by_index(
	          bucket_list,
	          0,
	          0,
	          0,
	          (size64_t) 0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_set_element_by_index(
	          bucket_list,
	          1,
	          0,
	          NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE,
	          (size64_t) 0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 data + 6,
	 NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE );

	data[ 0 ] = 0x02;
	data[ 1 ] = 0x42;

	byte_stream_copy_from_uint32_little_endian(
	 data + NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE + 6,
	 NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE );

	data[ NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE ]     = 0x02;
	data[ NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE + 1 ] = 0x42;

	/* Test error cases
	 */
	result = libnsfdb_bucket_list_get_bucket_by_index(
	          bucket_list,
	          file_io_handle,
	          bucket_cache,
	          0,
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

	result = libnsfdb_bucket_list_get_bucket_by_index(
	          NULL,
	          file_io_handle,
	          bucket_cache,
	          1,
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

	result = libnsfdb_bucket_list_get_bucket_by_index(
	          bucket_list,
	          file_io_handle,
	          bucket_cache,
	          3,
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

	/* Test regular cases
	 */
	result = libnsfdb_bucket_list_get_bucket_by_index(
	          bucket_list,
	          file_io_handle,
	          bucket_cache,
	          1,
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

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "bucket->data_size",
	 bucket->data_size,
	 NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE );

	bucket = NULL;

	result = libnsfdb_bucket_list_get_bucket_by_index(
	          bucket_list,
	          file_io_handle,
	          bucket_cache,
	          2,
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

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "bucket->data_size",
	 bucket->data_size,
	 NSFDB_TEST_BUCKET_LIST_BUCKET_SIZE );

	bucket = NULL;

	/* Clean up
	 */
	result = libfdata_list_free(
	          &bucket_list,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket_list",
	 bucket_list );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "bucket_cache",
	 bucket_cache );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nsfdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( bucket_list != NULL )
	{
		libfdata_list_free(
		 &bucket_list,
		 NULL );
	}
	if( bucket_cache != NULL )
	{
		libfcache_cache_free(
		 &bucket_cache,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		nsfdb_test_close_file_io_handle(
		 &file_io_handle,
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
	 "libnsfdb_bucket_list_get_bucket_by_index",
	 nsfdb_test_bucket_list_get_bucket_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
