/*
 * Library checksum test program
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

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Calculates the little-endian XOR-32 of a buffer as used by
 * libnsfdb_checksum_calculate_little_endian_xor32
 * Returns the checksum value
 */
static uint32_t nsfdb_test_checksum_calculate_little_endian_xor32_reference(
                 const uint8_t *buffer,
                 size_t size )
{
	size_t byte_size        = 0;
	size_t chunk_offset     = 0;
	uint32_t checksum_value = 0;
	uint32_t value_32bit    = 0;

	for( chunk_offset = 0;
	     chunk_offset < size;
	     chunk_offset += 4 )
	{
		byte_size = size - chunk_offset;

		value_32bit = 0;
		if( byte_size >= 4 )
		{
			value_32bit |= (uint32_t) buffer[ chunk_offset + 3 ];
			value_32bit <<= 8;
		}
		if( byte_size >= 3 )
		{
			value_32bit |= (uint32_t) buffer[ chunk_offset + 2 ];
			value_32bit <<= 8;
		}
		if( byte_size >= 2 )
		{
			value_32bit |= (uint32_t) buffer[ chunk_offset + 1 ];
			value_32bit <<= 8;
		}
		value_32bit |= (uint32_t) buffer[ chunk_offset ];

		checksum_value ^= value_32bit;
	}
	return( checksum_value );
}

/* Tests the libnsfdb_checksum_calculate_little_endian_xor32 function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_checksum_calculate_little_endian_xor32(
     void )
{
	uint8_t buffer[ 128 ];

	libcerror_error_t *error = NULL;
	size_t byte_index        = 0;
	size_t offset            = 0;
	size_t size              = 0;
	uint32_t checksum_value  = 0;
	uint32_t expected_value  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( byte_index = 0;
	     byte_index < sizeof( buffer );
	     byte_index++ )
	{
		buffer[ byte_index ] = (uint8_t) byte_index;
	}
	for( size = 0;
	     size < ( sizeof( buffer ) - 8 );
	     size++ )
	{
		for( offset = 0;
		     offset < 8;
		     offset++ )
		{
			checksum_value = 0;

			result = libnsfdb_checksum_calculate_little_endian_xor32(
			          &checksum_value,
			          &( buffer[ offset ] ),
			          size,
			          0,
			          &error );

			NSFDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			NSFDB_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			expected_value = nsfdb_test_checksum_calculate_little_endian_xor32_reference(
			                  &( buffer[ offset ] ),
			                  size );

			NSFDB_TEST_ASSERT_EQUAL_UINT32(
			 "checksum_value",
			 checksum_value,
			 expected_value );
		}
	}
	/* Test the initial value
	 */
	checksum_value = 0;

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          buffer,
	          0,
	          0x12345678,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "checksum_value",
	 checksum_value,
	 0x12345678 );

	checksum_value = 0;

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          buffer,
	          sizeof( buffer ),
	          0x12345678,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	expected_value = nsfdb_test_checksum_calculate_little_endian_xor32_reference(
	                  buffer,
	                  sizeof( buffer ) );

	NSFDB_TEST_ASSERT_EQUAL_UINT32(
	 "checksum_value",
	 checksum_value,
	 ( expected_value ^ 0x12345678 ) );

	/* Test error cases
	 */
	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          NULL,
	          buffer,
	          sizeof( buffer ),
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

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          NULL,
	          sizeof( buffer ),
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

	result = libnsfdb_checksum_calculate_little_endian_xor32(
	          &checksum_value,
	          buffer,
	          (size_t) SSIZE_MAX + 1,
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
	 "libnsfdb_checksum_calculate_little_endian_xor32",
	 nsfdb_test_checksum_calculate_little_endian_xor32 );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
