/*
 * Library compression test program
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

#include "../libnsfdb/libnsfdb_compression.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

uint8_t nsfdb_test_compression_compressed_data1[ 7 ] = {
	0x14, 0x44, 0x68, 0x81, 0x00, 0x00, 0x00 };

uint8_t nsfdb_test_compression_expected_data1[ 4 ] = {
	0x41, 0x42, 0x41, 0x42 };

uint8_t nsfdb_test_compression_unsupported_value_data1[ 2 ] = {
	0x33, 0x00 };

uint8_t nsfdb_test_compression_truncated_data1[ 1 ] = {
	0x04 };

uint8_t nsfdb_test_compression_out_of_bounds_data1[ 2 ] = {
	0xbc, 0x00 };

/* Tests the libnsfdb_compression_cx_decompress function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_compression_cx_decompress(
     void )
{
	uint8_t uncompressed_data[ 256 ];

	libcerror_error_t *error      = NULL;
	size_t byte_index             = 0;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	uncompressed_data_size = sizeof( uncompressed_data );

	if( memory_set(
	     uncompressed_data,
	     0,
	     uncompressed_data_size ) == NULL )
	{
		goto on_error;
	}
	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          uncompressed_data_size,
	          nsfdb_test_compression_compressed_data1,
	          sizeof( nsfdb_test_compression_compressed_data1 ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( byte_index = 0;
	     byte_index < sizeof( nsfdb_test_compression_expected_data1 );
	     byte_index++ )
	{
		NSFDB_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data",
		 uncompressed_data[ byte_index ],
		 nsfdb_test_compression_expected_data1[ byte_index ] );
	}
	/* Test error cases
	 */
	result = libnsfdb_compression_cx_decompress(
	          NULL,
	          sizeof( uncompressed_data ),
	          nsfdb_test_compression_compressed_data1,
	          sizeof( nsfdb_test_compression_compressed_data1 ),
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

	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          (size_t) -1,
	          nsfdb_test_compression_compressed_data1,
	          sizeof( nsfdb_test_compression_compressed_data1 ),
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

	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          sizeof( uncompressed_data ),
	          NULL,
	          sizeof( nsfdb_test_compression_compressed_data1 ),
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

	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          sizeof( uncompressed_data ),
	          nsfdb_test_compression_compressed_data1,
	          (size_t) -1,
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

	/* The lowest 3-bits of the first compressed byte must be
	 * greater than 3
	 */
	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          sizeof( uncompressed_data ),
	          nsfdb_test_compression_unsupported_value_data1,
	          sizeof( nsfdb_test_compression_unsupported_value_data1 ),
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

	/* The compressed data is truncated
	 */
	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          sizeof( uncompressed_data ),
	          nsfdb_test_compression_truncated_data1,
	          sizeof( nsfdb_test_compression_truncated_data1 ),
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

	/* The compression tuple offset is out of bounds
	 */
	result = libnsfdb_compression_cx_decompress(
	          uncompressed_data,
	          sizeof( uncompressed_data ),
	          nsfdb_test_compression_out_of_bounds_data1,
	          sizeof( nsfdb_test_compression_out_of_bounds_data1 ),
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
	 "libnsfdb_compression_cx_decompress",
	 nsfdb_test_compression_cx_decompress );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
