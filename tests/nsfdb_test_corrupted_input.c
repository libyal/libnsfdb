/*
 * Corrupted input test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nsfdb_test_getopt.h"
#include "nsfdb_test_libbfio.h"
#include "nsfdb_test_libcerror.h"
#include "nsfdb_test_libnsfdb.h"
#include "nsfdb_test_macros.h"
#include "nsfdb_test_memory.h"
#include "nsfdb_test_unused.h"

#if !defined( LIBNSFDB_HAVE_BFIO )

/* Opens a file using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBNSFDB_EXTERN \
int libnsfdb_file_open_file_io_handle(
     libnsfdb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libnsfdb_error_t **error );

#endif /* !defined( LIBNSFDB_HAVE_BFIO ) */

/* Reads the source file into a newly allocated buffer
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_corrupted_input_read_file(
      const system_character_t *source,
      uint8_t **data,
      size_t *data_size )
{
	uint8_t *file_data = NULL;
	FILE *stream       = NULL;
	size_t chunk_size  = 8192;
	size_t read_size   = 0;
	size_t size        = 0;

	file_data = memory_allocate(
	             chunk_size );

	if( file_data == NULL )
	{
		return( 0 );
	}
	size = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	stream = file_stream_open_wide(
	          source,
	          _SYSTEM_STRING( FILE_STREAM_BINARY_OPEN_READ ) );
#else
	stream = file_stream_open(
	          source,
	          FILE_STREAM_BINARY_OPEN_READ );
#endif

	if( stream == NULL )
	{
		memory_free(
		 file_data );

		return( 0 );
	}
	while( 1 )
	{
		if( size == 0 )
		{
			size = chunk_size;
		}
		else
		{
			file_data = memory_reallocate(
			             file_data,
			             size + chunk_size );

			if( file_data == NULL )
			{
				goto on_error;
			}
			size += chunk_size;
		}
		read_size = file_stream_read(
		             stream,
		             &( file_data[ size - chunk_size ] ),
		             chunk_size );

		if( read_size < chunk_size )
		{
			break;
		}
	}
	file_stream_close(
	 stream );

	if( size > chunk_size )
	{
		file_data = memory_reallocate(
		             file_data,
		             size - chunk_size + read_size );

		if( file_data == NULL )
		{
			goto on_error;
		}
	}
	*data = file_data;
	*data_size = size - chunk_size + read_size;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	memory_free(
	 file_data );

	return( 0 );
}

/* Opens the data using a memory range IO handle and enumerates the notes
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_corrupted_input_open_data(
      uint8_t *data,
      size_t data_size )
{
	uint8_t note_types[ 3 ]          = { LIBNSFDB_NOTE_TYPE_ALL, LIBNSFDB_NOTE_TYPE_DATA, LIBNSFDB_NOTE_TYPE_NON_DATA };
	libbfio_handle_t *file_io_handle = NULL;
	libnsfdb_file_t *file            = NULL;
	libnsfdb_note_t *note            = NULL;
	libcerror_error_t *error         = NULL;
	size_t note_type_index           = 0;
	uint8_t note_type                = 0;
	int number_of_notes              = 0;
	int note_index                   = 0;
	int result                       = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     data,
	     data_size,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libnsfdb_file_initialize(
	     &file,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libnsfdb_file_open_file_io_handle(
	     file,
	     file_io_handle,
	     LIBNSFDB_OPEN_READ,
	     NULL ) != 1 )
	{
		/* Opening the corrupted data is expected to fail
		 */
		result = 1;

		goto on_error;
	}
	/* Enumerate the notes of the corrupted data in a graceful manner
	 */
	for( note_type_index = 0;
	     note_type_index < ( sizeof( note_types ) / sizeof( note_types[ 0 ] ) );
	     note_type_index++ )
	{
		note_type = note_types[ note_type_index ];

		result = libnsfdb_file_get_number_of_notes(
		          file,
		          note_type,
		          &number_of_notes,
		          NULL );

		if( result == 1 )
		{
			for( note_index = 0;
			     note_index < number_of_notes;
			     note_index++ )
			{
				note = NULL;

				result = libnsfdb_file_get_note(
				          file,
				          note_type,
				          note_index,
				          &note,
				          NULL );

				if( result == 1 )
				{
					result = libnsfdb_note_free(
					          &note,
					          NULL );

					if( result != 1 )
					{
						goto on_error;
					}
				}
				else
				{
					result = 1;
				}
			}
		}
	}
	libnsfdb_file_close(
	 file,
	 NULL );

	libnsfdb_file_free(
	 &file,
	 NULL );

	file = NULL;

on_error:
	if( note != NULL )
	{
		libnsfdb_note_free(
		 &note,
		 NULL );
	}
	if( file != NULL )
	{
		libnsfdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 1 );
}

/* Tests that corrupted input is handled gracefully
 * Returns 1 if successful or 0 if not
 */
int nsfdb_test_corrupted_input(
      const system_character_t *source )
{
	uint8_t *corrupted_data = NULL;
	uint8_t *data           = NULL;
	void *memcpy_result     = NULL;
	void *memset_result     = NULL;
	size_t data_size        = 0;
	size_t offset           = 0;
	size_t truncated_size   = 0;
	int result              = 0;

	/* Test reading the source file
	 */
	result = nsfdb_test_corrupted_input_read_file(
	          source,
	          &data,
	          &data_size );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	NSFDB_TEST_ASSERT_GREATER_THAN_INT(
	 "data_size",
	 (int) data_size,
	 0 );

	corrupted_data = memory_allocate(
	                  data_size );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "corrupted_data",
	 corrupted_data );

	memset_result = memory_set(
	                 corrupted_data,
	                 0,
	                 data_size );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 corrupted_data,
	                 data,
	                 data_size );

	NSFDB_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	/* Test opening the uncorrupted data
	 */
	result = nsfdb_test_corrupted_input_open_data(
	          data,
	          data_size );

	NSFDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening the data with a single byte corrupted
	 */
	for( offset = 0;
	     offset < data_size;
	     offset++ )
	{
		corrupted_data[ offset ] = (uint8_t) ~( data[ offset ] );

		result = nsfdb_test_corrupted_input_open_data(
		          corrupted_data,
		          data_size );

		if( result != 1 )
		{
			goto on_error;
		}
		corrupted_data[ offset ] = data[ offset ];
	}
	/* Test opening the data truncated at various sizes
	 */
	for( truncated_size = 0;
	     truncated_size <= data_size;
	     truncated_size += 8 )
	{
		result = nsfdb_test_corrupted_input_open_data(
		          data,
		          truncated_size );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	memory_free(
	 corrupted_data );

	corrupted_data = NULL;

	memory_free(
	 data );

	data = NULL;

	return( 1 );

on_error:
	if( corrupted_data != NULL )
	{
		memory_free(
		 corrupted_data );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = nsfdb_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( source != NULL )
	{
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
		NSFDB_TEST_RUN_WITH_ARGS(
		 "nsfdb_test_corrupted_input",
		 nsfdb_test_corrupted_input,
		 source );
#endif
	}
	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
