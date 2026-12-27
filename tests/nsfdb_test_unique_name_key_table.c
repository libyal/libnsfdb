/*
 * Unique Name Key (UNK) table test program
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

#include "../libnsfdb/libnsfdb_unique_name_key.h"
#include "../libnsfdb/libnsfdb_unique_name_key_table.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_unique_name_key_table_read function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_unique_name_key_table_read(
     void )
{
	uint8_t unk_data[ 32 ];

	libcdata_array_t *unique_name_key_table     = NULL;
	libcerror_error_t *error                    = NULL;
	libnsfdb_unique_name_key_t *unique_name_key = NULL;
	intptr_t *entry                             = NULL;
	ssize_t result                              = 0;
	int number_of_entries                       = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 2;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests             = 1;
#endif
#endif

	/* Build the UNK data fixture that contains 2 unique name keys
	 * entry 0: name offset 0 name length 4 note item type 0x01 note item class 0x02
	 * entry 1: name offset 4 name length 3 note item type 0x03 note item class 0x04
	 */
	if( memory_set(
	     unk_data,
	     0,
	     sizeof( unk_data ) ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( unk_data[ 0 ] ),
	 0 );

	byte_stream_copy_from_uint16_little_endian(
	 &( unk_data[ 4 ] ),
	 4 );

	unk_data[ 6 ] = 0x01;
	unk_data[ 7 ] = 0x02;

	byte_stream_copy_from_uint32_little_endian(
	 &( unk_data[ 10 ] ),
	 4 );

	byte_stream_copy_from_uint16_little_endian(
	 &( unk_data[ 14 ] ),
	 3 );

	unk_data[ 16 ] = 0x03;
	unk_data[ 17 ] = 0x04;

	unk_data[ 24 ] = 'A';
	unk_data[ 25 ] = 'B';
	unk_data[ 26 ] = 'C';
	unk_data[ 27 ] = 'D';
	unk_data[ 28 ] = 'E';
	unk_data[ 29 ] = 'F';
	unk_data[ 30 ] = 'G';
	unk_data[ 31 ] = 'H';

	/* Test libnsfdb_unique_name_key_table_read with 0 unique name keys
	 */
	result = libcdata_array_initialize(
	          &unique_name_key_table,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "unique_name_key_table",
	 unique_name_key_table );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          sizeof( unk_data ),
	          0,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          unique_name_key_table,
	          &number_of_entries,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libnsfdb_unique_name_key_table_read(
	          NULL,
	          unk_data,
	          sizeof( unk_data ),
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          NULL,
	          sizeof( unk_data ),
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          (size_t) SSIZE_MAX + 1,
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading with an UNK data size that is too small
	 * for the unique name key entries
	 */
	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          10,
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading with an UNK data size that is too small
	 * for the unique name key entries and text
	 */
	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          24,
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading with a unique name key name offset value out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( unk_data[ 0 ] ),
	 10 );

	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          sizeof( unk_data ),
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading with a unique name key name length value out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( unk_data[ 0 ] ),
	 6 );

	byte_stream_copy_from_uint16_little_endian(
	 &( unk_data[ 4 ] ),
	 5 );

	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          sizeof( unk_data ),
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Restore the fixture entry 0 values
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( unk_data[ 0 ] ),
	 0 );

	byte_stream_copy_from_uint16_little_endian(
	 &( unk_data[ 4 ] ),
	 4 );

	/* Test reading the UNK data that contains 2 unique name keys
	 */
	result = libnsfdb_unique_name_key_table_read(
	          unique_name_key_table,
	          unk_data,
	          sizeof( unk_data ),
	          2,
	          8,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 32 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          unique_name_key_table,
	          &number_of_entries,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 2 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the first unique name key
	 */
	result = libcdata_array_get_entry_by_index(
	          unique_name_key_table,
	          0,
	          &entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "entry",
	 entry );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	unique_name_key = (libnsfdb_unique_name_key_t *) entry;

	NSFDB_TEST_ASSERT_EQUAL_SIZE(
	 "unique_name_key->name_size",
	 unique_name_key->name_size,
	 (size_t) 5 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 0 ]",
	 unique_name_key->name[ 0 ],
	 'A' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 1 ]",
	 unique_name_key->name[ 1 ],
	 'B' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 2 ]",
	 unique_name_key->name[ 2 ],
	 'C' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 3 ]",
	 unique_name_key->name[ 3 ],
	 'D' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 4 ]",
	 unique_name_key->name[ 4 ],
	 0 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->note_item_type",
	 unique_name_key->note_item_type,
	 0x01 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->note_item_class",
	 unique_name_key->note_item_class,
	 0x02 );

	/* Test the second unique name key
	 */
	result = libcdata_array_get_entry_by_index(
	          unique_name_key_table,
	          1,
	          &entry,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "entry",
	 entry );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	unique_name_key = (libnsfdb_unique_name_key_t *) entry;

	NSFDB_TEST_ASSERT_EQUAL_SIZE(
	 "unique_name_key->name_size",
	 unique_name_key->name_size,
	 (size_t) 4 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 0 ]",
	 unique_name_key->name[ 0 ],
	 'E' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 1 ]",
	 unique_name_key->name[ 1 ],
	 'F' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 2 ]",
	 unique_name_key->name[ 2 ],
	 'G' );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->name[ 3 ]",
	 unique_name_key->name[ 3 ],
	 0 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->note_item_type",
	 unique_name_key->note_item_type,
	 0x03 );

	NSFDB_TEST_ASSERT_EQUAL_UINT8(
	 "unique_name_key->note_item_class",
	 unique_name_key->note_item_class,
	 0x04 );

	/* Test freeing the unique name key table
	 */
	result = libcdata_array_free(
	          &unique_name_key_table,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_unique_name_key_free,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_SSIZE(
	 "result",
	 result,
	 (ssize_t) 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "unique_name_key_table",
	 unique_name_key_table );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Initialize test
		 */
		result = libcdata_array_initialize(
		          &unique_name_key_table,
		          0,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NOT_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test libnsfdb_unique_name_key_table_read with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_unique_name_key_table_read(
		          unique_name_key_table,
		          unk_data,
		          sizeof( unk_data ),
		          2,
		          8,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_SSIZE(
			 "result",
			 result,
			 (ssize_t) -1 );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		/* Clean up
		 */
		result = libcdata_array_free(
		          &unique_name_key_table,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_unique_name_key_free,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Initialize test
		 */
		result = libcdata_array_initialize(
		          &unique_name_key_table,
		          0,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NOT_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test libnsfdb_unique_name_key_table_read with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_unique_name_key_table_read(
		          unique_name_key_table,
		          unk_data,
		          sizeof( unk_data ),
		          2,
		          8,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_SSIZE(
			 "result",
			 result,
			 (ssize_t) -1 );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		/* Clean up
		 */
		result = libcdata_array_free(
		          &unique_name_key_table,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_unique_name_key_free,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Initialize test
		 */
		result = libcdata_array_initialize(
		          &unique_name_key_table,
		          0,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NOT_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test libnsfdb_unique_name_key_table_read with memcpy failing
		 */
		nsfdb_test_memcpy_attempts_before_fail = test_number;

		result = libnsfdb_unique_name_key_table_read(
		          unique_name_key_table,
		          unk_data,
		          sizeof( unk_data ),
		          2,
		          8,
		          &error );

		if( nsfdb_test_memcpy_attempts_before_fail != -1 )
		{
			nsfdb_test_memcpy_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else
		{
			NSFDB_TEST_ASSERT_EQUAL_SSIZE(
			 "result",
			 result,
			 (ssize_t) -1 );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		/* Clean up
		 */
		result = libcdata_array_free(
		          &unique_name_key_table,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_unique_name_key_free,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_SSIZE(
		 "result",
		 result,
		 (ssize_t) 1 );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "unique_name_key_table",
		 unique_name_key_table );

		NSFDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( unique_name_key_table != NULL )
	{
		libcdata_array_free(
		 &unique_name_key_table,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libnsfdb_unique_name_key_free,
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
	 "libnsfdb_unique_name_key_table_read",
	 nsfdb_test_unique_name_key_table_read );

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )
on_error:
	return( EXIT_FAILURE );
#endif
}
