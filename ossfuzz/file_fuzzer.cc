/*
 * OSS-Fuzz target for libnsfdb file type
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libnsfdb.h"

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

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	static const uint8_t note_types[] = {
		LIBNSFDB_NOTE_TYPE_ALL,
		LIBNSFDB_NOTE_TYPE_DATA,
		LIBNSFDB_NOTE_TYPE_NON_DATA
	};
	libbfio_handle_t *file_io_handle = NULL;
	libnsfdb_file_t *file            = NULL;
	libnsfdb_note_t *note            = NULL;
	uint8_t note_type                = 0;
	uint32_t note_identifier          = 0;
	int note_index                   = 0;
	int note_type_index              = 0;
	int number_of_notes              = 0;
	int number_of_values             = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libnsfdb_file_initialize(
	     &file,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libnsfdb_file_open_file_io_handle(
	     file,
	     file_io_handle,
	     LIBNSFDB_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libnsfdb;
	}
	for( note_type_index = 0;
	     note_type_index < (int) ( sizeof( note_types ) / sizeof( note_types[ 0 ] ) );
	     note_type_index++ )
	{
		note_type = note_types[ note_type_index ];

		if( libnsfdb_file_get_number_of_notes(
		     file,
		     note_type,
		     &number_of_notes,
		     NULL ) != 1 )
		{
			continue;
		}
		for( note_index = 0;
		     note_index < number_of_notes
		 && note_index < 8;
		     note_index++ )
		{
			if( libnsfdb_file_get_note(
			     file,
			     note_type,
			     note_index,
			     &note,
			     NULL ) != 1 )
			{
				continue;
			}
			/* TODO: iterate over the note values when the API provides
			 * access to them.
			 */
			if( libnsfdb_note_get_number_of_values(
			     note,
			     &number_of_values,
			     NULL ) != 1 )
			{
				;
			}
			libnsfdb_note_free(
			 &note,
			 NULL );
		}
		for( note_identifier = 0;
		     note_identifier < 4;
		     note_identifier++ )
		{
			if( libnsfdb_file_get_note_by_identifier(
			     file,
			     note_type,
			     note_identifier,
			     &note,
			     NULL ) != 1 )
			{
				continue;
			}
			libnsfdb_note_free(
			 &note,
			 NULL );
		}
	}
	libnsfdb_file_close(
	 file,
	 NULL );

on_error_libnsfdb:
	libnsfdb_file_free(
	 &file,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
