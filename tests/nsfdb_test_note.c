/*
 * Library note type test program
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

#include "../libnsfdb/libnsfdb_definitions.h"
#include "../libnsfdb/libnsfdb_note.h"
#include "../libnsfdb/libnsfdb_unique_name_key.h"
#include "../libnsfdb/nsfdb_bucket.h"
#include "../libnsfdb/nsfdb_note.h"

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

/* Tests the libnsfdb_note_initialize, libnsfdb_note_clone and
 * libnsfdb_note_get_number_of_values functions
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_note_initialize(
      void )
{
	uint8_t data[ 64 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libnsfdb_io_handle_t *io_handle   = NULL;
	libnsfdb_note_t *note             = NULL;
	libnsfdb_note_t *destination_note = NULL;
	libnsfdb_rrv_value_t *rrv_value   = NULL;
	libcerror_error_t *error          = NULL;
	void *memset_result               = NULL;
	int number_of_values              = 0;
	int result                        = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 2;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( memset_result == NULL )
	{
		goto on_error;
	}
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_io_handle_initialize(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000000,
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
	result = libnsfdb_note_initialize(
	          NULL,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          NULL,
	          NULL,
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

	note = (libnsfdb_note_t *) 0x12345678UL;

	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	note = NULL;

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnsfdb_note_initialize(
	          &note,
	          NULL,
	          io_handle,
	          rrv_value,
	          NULL,
	          NULL,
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

	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          NULL,
	          rrv_value,
	          NULL,
	          NULL,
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

	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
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

#if defined( HAVE_NSFDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libnsfdb_note_initialize with malloc failing
		 */
		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_note_initialize(
		          &note,
		          file_io_handle,
		          io_handle,
		          rrv_value,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          &error );

		if( nsfdb_test_malloc_attempts_before_fail != -1 )
		{
			nsfdb_test_malloc_attempts_before_fail = -1;

			if( note != NULL )
			{
				libnsfdb_note_free(
				 &note,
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
			 "note",
			 note );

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
		/* Test libnsfdb_note_initialize with memset failing
		 */
		nsfdb_test_memset_attempts_before_fail = test_number;

		result = libnsfdb_note_initialize(
		          &note,
		          file_io_handle,
		          io_handle,
		          rrv_value,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          &error );

		if( nsfdb_test_memset_attempts_before_fail != -1 )
		{
			nsfdb_test_memset_attempts_before_fail = -1;

			if( note != NULL )
			{
				libnsfdb_note_free(
				 &note,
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
			 "note",
			 note );

			NSFDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "note",
	 note );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the number of values of a note with an unsupported RRV value type
	 */
	result = libnsfdb_note_get_number_of_values(
	          note,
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

	/* Test cloning the note
	 */
	result = libnsfdb_note_clone(
	          NULL,
	          note,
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

	result = libnsfdb_note_clone(
	          &note,
	          note,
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

	result = libnsfdb_note_clone(
	          &destination_note,
	          NULL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "destination_note",
	 destination_note );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_note_clone(
	          &destination_note,
	          note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "destination_note",
	 destination_note );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnsfdb_note_free(
	          &destination_note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "destination_note",
	 destination_note );

	/* Clean up
	 */
	result = libnsfdb_note_free(
	          &note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "note",
	 note );

	result = libnsfdb_rrv_value_free(
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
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
	if( note != NULL )
	{
		libnsfdb_note_free(
		 &note,
		 NULL );
	}
	if( destination_note != NULL )
	{
		libnsfdb_note_free(
		 &destination_note,
		 NULL );
	}
	if( rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &rrv_value,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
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

/* Helper to build a single-slot bucket image in buffer
 */
static void nsfdb_test_note_write_bucket(
             uint8_t *bucket_buffer,
             size_t bucket_size,
             uint16_t slot_offset,
             uint16_t slot_size )
{
	nsfdb_bucket_header_t *header = NULL;

	header = (nsfdb_bucket_header_t *) bucket_buffer;

	header->signature   = 0x02;
	header->header_size = 0x42;

	byte_stream_copy_from_uint32_little_endian(
	 header->size,
	 (uint32_t) bucket_size );

	byte_stream_copy_from_uint32_little_endian(
	 header->number_of_slots,
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 header->footer_size,
	 (uint32_t) sizeof( nsfdb_bucket_footer_t ) );

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_buffer[ bucket_size - sizeof( nsfdb_bucket_footer_t ) - 4 ] ),
	 slot_offset );

	byte_stream_copy_from_uint16_little_endian(
	 &( bucket_buffer[ bucket_size - sizeof( nsfdb_bucket_footer_t ) - 2 ] ),
	 slot_size );
}

/* Helper to reset the summary bucket cache and verify libnsfdb_note_read fails
 * Returns 1 if successful or 0 if not
 */
static int nsfdb_test_note_read_expect_error(
            libbfio_handle_t *file_io_handle,
            libnsfdb_io_handle_t *io_handle,
            libnsfdb_rrv_value_t *rrv_value,
            libfdata_list_t *summary_bucket_list,
            libfcache_cache_t **summary_bucket_cache,
            libfdata_list_t *non_summary_bucket_list,
            libfcache_cache_t *non_summary_bucket_cache )
{
	libcerror_error_t *error = NULL;
	libnsfdb_note_t *note    = NULL;
	int result               = 0;

	result = libfcache_cache_free(
	          summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          summary_bucket_cache,
	          2,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          *summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_read(
	          (libnsfdb_internal_note_t *) note,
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

	result = libnsfdb_note_free(
	          &note,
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
	if( note != NULL )
	{
		libnsfdb_note_free(
		 &note,
		 NULL );
	}
	return( 0 );
}

/* Tests the libnsfdb_note_read function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_note_read(
     void )
{
	uint8_t storage_data[ 512 ];

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfcache_cache_t *non_summary_bucket_cache  = NULL;
	libfcache_cache_t *summary_bucket_cache      = NULL;
	libfdata_list_t *non_summary_bucket_list     = NULL;
	libfdata_list_t *summary_bucket_list         = NULL;
	libnsfdb_internal_note_t *internal_note      = NULL;
	libnsfdb_io_handle_t *io_handle              = NULL;
	libnsfdb_note_t *note                        = NULL;
	libnsfdb_rrv_value_t *rrv_value              = NULL;
	libnsfdb_unique_name_key_t *unique_name_key  = NULL;
	nsfdb_note_header_t *note_header             = NULL;
	nsfdb_note_item_t *note_items                = NULL;
	uint8_t *note_slot_data                      = NULL;
	void *memset_result                          = NULL;
	size_t bucket_size                           = 256;
	size_t note_size                             = 0;
	int entry_index                              = 0;
	int number_of_values                         = 0;
	int result                                   = 0;

#if defined( HAVE_NSFDB_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 6;
	int test_number                              = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 storage_data,
	                 0,
	                 sizeof( storage_data ) );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Bucket 0 (summary) at offset 0, Bucket 1 (non-summary) at offset 256
	 */
	note_size      = sizeof( nsfdb_note_header_t ) + ( 3 * sizeof( nsfdb_note_item_t ) ) + 4;
	note_slot_data = &( storage_data[ sizeof( nsfdb_bucket_header_t ) ] );

	nsfdb_test_note_write_bucket(
	 storage_data,
	 bucket_size,
	 (uint16_t) sizeof( nsfdb_bucket_header_t ),
	 (uint16_t) note_size );

	nsfdb_test_note_write_bucket(
	 &( storage_data[ bucket_size ] ),
	 bucket_size,
	 (uint16_t) sizeof( nsfdb_bucket_header_t ),
	 (uint16_t) 16 );

	note_header = (nsfdb_note_header_t *) note_slot_data;

	byte_stream_copy_from_uint16_little_endian(
	 note_header->signature,
	 (uint16_t) 0x0004 );

	byte_stream_copy_from_uint32_little_endian(
	 note_header->size,
	 (uint32_t) note_size );

	byte_stream_copy_from_uint16_little_endian(
	 note_header->number_of_note_items,
	 (uint16_t) 3 );

	/* Point to non-summary bucket 1, slot 1 (0x81000001)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 note_header->non_summary_data_identifier,
	 (uint32_t) 0x81000001UL );

	note_items = (nsfdb_note_item_t *) ( note_slot_data + sizeof( nsfdb_note_header_t ) );

	/* Item 0: summary item with 4 bytes of data
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].unk_table_index,
	 (uint16_t) 0 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].field_flags,
	 (uint16_t) LIBNSFDB_NOTE_ITEM_FIELD_FLAG_SUMMARY );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].data_size,
	 (uint16_t) 4 );

	/* Item 1: summary item with 0 bytes of data
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 1 ].unk_table_index,
	 (uint16_t) 0 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 1 ].field_flags,
	 (uint16_t) LIBNSFDB_NOTE_ITEM_FIELD_FLAG_SUMMARY );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 1 ].data_size,
	 (uint16_t) 0 );

	/* Item 2: non-summary item
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 2 ].unk_table_index,
	 (uint16_t) 0 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 2 ].field_flags,
	 (uint16_t) 0 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 2 ].data_size,
	 (uint16_t) 4 );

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

	result = libnsfdb_unique_name_key_initialize(
	          &unique_name_key,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          io_handle->unique_name_key_table,
	          &entry_index,
	          (intptr_t *) unique_name_key,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	unique_name_key = NULL;

	result = libfcache_cache_initialize(
	          &summary_bucket_cache,
	          2,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &summary_bucket_list,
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

	result = libfdata_list_append_element(
	          summary_bucket_list,
	          &entry_index,
	          0,
	          0,
	          (size64_t) bucket_size,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &non_summary_bucket_cache,
	          2,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_initialize(
	          &non_summary_bucket_list,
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

	result = libfdata_list_append_element(
	          non_summary_bucket_list,
	          &entry_index,
	          0,
	          (off64_t) bucket_size,
	          (size64_t) bucket_size,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_initialize(
	          &rrv_value,
	          0x00000100UL,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_rrv_value_set_bucket_slot_identifier(
	          rrv_value,
	          1,
	          1,
	          0,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on libnsfdb_note_read
	 */
	result = libnsfdb_note_read(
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

	/* Test regular case via libnsfdb_note_get_number_of_values (lazy read)
	 */
	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_get_number_of_values(
	          note,
	          &number_of_values,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 3 );

	NSFDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test calling libnsfdb_note_get_number_of_values with NULL output
	 */
	result = libnsfdb_note_get_number_of_values(
	          note,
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

	/* Test reading again when values are already set
	 */
	internal_note = (libnsfdb_internal_note_t *) note;

	result = libnsfdb_note_read(
	          internal_note,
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

	result = libnsfdb_note_free(
	          &note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases with corrupted note headers and items
	 */
	/* 1. Unsupported note signature
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_header->signature,
	 (uint16_t) 0x9999 );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 note_header->signature,
	 (uint16_t) 0x0004 );

	/* 2. Mismatched note size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 note_header->size,
	 (uint32_t) ( note_size + 4 ) );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 note_header->size,
	 (uint32_t) note_size );

	/* 3. Unsupported non-summary data identifier (missing 0x80000000 bit)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 note_header->non_summary_data_identifier,
	 (uint32_t) 0x00000001UL );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Out-of-bounds non-summary bucket index
	 */
	byte_stream_copy_from_uint32_little_endian(
	 note_header->non_summary_data_identifier,
	 (uint32_t) 0x81000005UL );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 5. Out-of-bounds non-summary slot index
	 */
	byte_stream_copy_from_uint32_little_endian(
	 note_header->non_summary_data_identifier,
	 (uint32_t) 0x85000001UL );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 note_header->non_summary_data_identifier,
	 (uint32_t) 0x81000001UL );

	/* 6. Too many note items for note data size
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_header->number_of_note_items,
	 (uint16_t) 100 );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 note_header->number_of_note_items,
	 (uint16_t) 3 );

	/* 7. Out-of-bounds UNK table index
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].unk_table_index,
	 (uint16_t) 10 );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].unk_table_index,
	 (uint16_t) 0 );

	/* 8. Note item data size exceeds remaining note data size
	 */
	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].data_size,
	 (uint16_t) 100 );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 note_items[ 0 ].data_size,
	 (uint16_t) 4 );

	/* 9. Missing summary bucket / slot / unsupported RRV value type
	 */
	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_note                      = (libnsfdb_internal_note_t *) note;
	internal_note->rrv_value->slot_index = 99;

	result = libnsfdb_note_read(
	          internal_note,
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

	internal_note->rrv_value->bucket_index = 99;
	internal_note->rrv_value->slot_index   = 1;

	result = libnsfdb_note_read(
	          internal_note,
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

	internal_note->rrv_value->type = LIBNSFDB_RRV_VALUE_TYPE_FILE_POSITION;

	result = libnsfdb_note_read(
	          internal_note,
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

	internal_note->io_handle = NULL;

	result = libnsfdb_note_read(
	          internal_note,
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

	internal_note->io_handle = io_handle;

	result = libnsfdb_note_free(
	          &note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 10. Truncated slot smaller than note header
	 */
	nsfdb_test_note_write_bucket(
	 storage_data,
	 bucket_size,
	 (uint16_t) sizeof( nsfdb_bucket_header_t ),
	 (uint16_t) 16 );

	result = nsfdb_test_note_read_expect_error(
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          &summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Restore valid bucket and pre-warm cache for malloc fault injection
	 */
	nsfdb_test_note_write_bucket(
	 storage_data,
	 bucket_size,
	 (uint16_t) sizeof( nsfdb_bucket_header_t ),
	 (uint16_t) note_size );

	result = libfcache_cache_free(
	          &summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &summary_bucket_cache,
	          2,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_initialize(
	          &note,
	          file_io_handle,
	          io_handle,
	          rrv_value,
	          summary_bucket_list,
	          summary_bucket_cache,
	          non_summary_bucket_list,
	          non_summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_read(
	          (libnsfdb_internal_note_t *) note,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_note_free(
	          &note,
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
		/* Test libnsfdb_note_read with malloc failing
		 */
		result = libnsfdb_note_initialize(
		          &note,
		          file_io_handle,
		          io_handle,
		          rrv_value,
		          summary_bucket_list,
		          summary_bucket_cache,
		          non_summary_bucket_list,
		          non_summary_bucket_cache,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		nsfdb_test_malloc_attempts_before_fail = test_number;

		result = libnsfdb_note_read(
		          (libnsfdb_internal_note_t *) note,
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
		result = libnsfdb_note_free(
		          &note,
		          &error );

		NSFDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_NSFDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libnsfdb_rrv_value_free(
	          &rrv_value,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_free(
	          &non_summary_bucket_list,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &non_summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_free(
	          &summary_bucket_list,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &summary_bucket_cache,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnsfdb_io_handle_free(
	          &io_handle,
	          &error );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( note != NULL )
	{
		libnsfdb_note_free(
		 &note,
		 NULL );
	}
	if( rrv_value != NULL )
	{
		libnsfdb_rrv_value_free(
		 &rrv_value,
		 NULL );
	}
	if( unique_name_key != NULL )
	{
		libnsfdb_unique_name_key_free(
		 &unique_name_key,
		 NULL );
	}
	if( non_summary_bucket_list != NULL )
	{
		libfdata_list_free(
		 &non_summary_bucket_list,
		 NULL );
	}
	if( non_summary_bucket_cache != NULL )
	{
		libfcache_cache_free(
		 &non_summary_bucket_cache,
		 NULL );
	}
	if( summary_bucket_list != NULL )
	{
		libfdata_list_free(
		 &summary_bucket_list,
		 NULL );
	}
	if( summary_bucket_cache != NULL )
	{
		libfcache_cache_free(
		 &summary_bucket_cache,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libnsfdb_io_handle_free(
		 &io_handle,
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

#endif /* defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT ) */

/* Tests the libnsfdb_note_free function
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_note_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libnsfdb_note_free(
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
	 "libnsfdb_note_initialize, libnsfdb_note_clone and libnsfdb_note_get_number_of_values",
	 nsfdb_test_note_initialize );

#endif

	NSFDB_TEST_RUN(
	 "libnsfdb_note_free",
	 nsfdb_test_note_free );

#if defined( __GNUC__ ) && !defined( LIBNSFDB_DLL_IMPORT )

	NSFDB_TEST_RUN(
	 "libnsfdb_note_read",
	 nsfdb_test_note_read );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

