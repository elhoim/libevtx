/*
 * Library chunks_table type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "evtx_test_data.h"
#include "evtx_test_functions.h"
#include "evtx_test_libbfio.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../libevtx/libevtx_chunk.h"
#include "../libevtx/libevtx_chunks_table.h"
#include "../libevtx/libevtx_file.h"
#include "../libevtx/libevtx_io_handle.h"
#include "../libevtx/libevtx_libcdata.h"
#include "../libevtx/libevtx_libfcache.h"
#include "../libevtx/libevtx_libfdata.h"
#include "../libevtx/libevtx_record_values.h"

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

/* Tests the libevtx_chunks_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunks_table_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libevtx_chunks_table_t *chunks_table = NULL;
	libevtx_io_handle_t *io_handle       = NULL;
	int result                           = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	result = libevtx_io_handle_initialize(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_chunks_table_initialize(
	          &chunks_table,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunks_table",
	 chunks_table );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunks_table_free(
	          &chunks_table,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunks_table",
	 chunks_table );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_chunks_table_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	chunks_table = (libevtx_chunks_table_t *) 0x12345678UL;

	result = libevtx_chunks_table_initialize(
	          &chunks_table,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	chunks_table = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_chunks_table_initialize(
	          &chunks_table,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libevtx_chunks_table_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = libevtx_chunks_table_initialize(
		          &chunks_table,
		          io_handle,
		          NULL,
		          NULL,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( chunks_table != NULL )
			{
				libevtx_chunks_table_free(
				 &chunks_table,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "chunks_table",
			 chunks_table );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libevtx_chunks_table_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = libevtx_chunks_table_initialize(
		          &chunks_table,
		          io_handle,
		          NULL,
		          NULL,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( chunks_table != NULL )
			{
				libevtx_chunks_table_free(
				 &chunks_table,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "chunks_table",
			 chunks_table );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libevtx_io_handle_free(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( chunks_table != NULL )
	{
		libevtx_chunks_table_free(
		 &chunks_table,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libevtx_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevtx_chunks_table_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunks_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevtx_chunks_table_free(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libevtx_chunks_table_read_record function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunks_table_read_record(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_chunks_table_t *chunks_table   = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	libfcache_cache_t *chunks_cache        = NULL;
	libfcache_cache_t *records_cache       = NULL;
	libfdata_list_t *records_list          = NULL;
	libfdata_vector_t *chunks_vector       = NULL;
	uint8_t *chunk_data                    = NULL;
	size_t first_record_offset             = 0;
	size_t recovered_record_offset         = 0;
	int element_index                      = 0;
	int result                             = 0;
	int segment_index                      = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          65536 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	result = evtx_test_data_build_chunk(
	          chunk_data,
	          1,
	          &first_record_offset,
	          &recovered_record_offset,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_io_handle_initialize(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          chunk_data,
	          65536,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_initialize(
	          &chunks_vector,
	          (size64_t) io_handle->chunk_size,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libevtx_io_handle_read_chunk,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunks_vector",
	 chunks_vector );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_append_segment(
	          chunks_vector,
	          &segment_index,
	          0,
	          0,
	          65536,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &chunks_cache,
	          2,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunks_cache",
	 chunks_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunks_table_initialize(
	          &chunks_table,
	          io_handle,
	          chunks_vector,
	          chunks_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunks_table",
	 chunks_table );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &records_list,
	          (intptr_t *) chunks_table,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libevtx_chunks_table_read_record,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "records_list",
	 records_list );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &records_cache,
	          4,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "records_cache",
	 records_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Element 0: active record
	 */
	result = libfdata_list_append_element(
	          records_list,
	          &element_index,
	          0,
	          (off64_t) first_record_offset,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Element 1: recovered record
	 */
	result = libfdata_list_append_element(
	          records_list,
	          &element_index,
	          0,
	          (off64_t) recovered_record_offset,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Element 2: offset with no record in chunk
	 */
	result = libfdata_list_append_element(
	          records_list,
	          &element_index,
	          0,
	          (off64_t) ( first_record_offset + 4 ),
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Element 3: offset out of bounds of chunk
	 */
	result = libfdata_list_append_element(
	          records_list,
	          &element_index,
	          0,
	          (off64_t) 70000,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_list_get_element_value_by_index(
	          records_list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) records_cache,
	          0,
	          (intptr_t **) &record_values,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading recovered record
	 */
	record_values = NULL;

	result = libfdata_list_get_element_value_by_index(
	          records_list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) records_cache,
	          1,
	          (intptr_t **) &record_values,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_list_get_element_value_by_index(
	          records_list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) records_cache,
	          2,
	          (intptr_t **) &record_values,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_list_get_element_value_by_index(
	          records_list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) records_cache,
	          3,
	          (intptr_t **) &record_values,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_chunks_table_read_record(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_chunks_table_read_record(
	          (intptr_t *) chunks_table,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          (off64_t) first_record_offset,
	          (size64_t) UINT32_MAX + 1,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid chunk index
	 */
	result = libevtx_chunks_table_read_record(
	          (intptr_t *) chunks_table,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          (off64_t) first_record_offset,
	          99,
	          0,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &records_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "records_cache",
	 records_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &records_list,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "records_list",
	 records_list );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunks_table_free(
	          &chunks_table,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunks_table",
	 chunks_table );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &chunks_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunks_cache",
	 chunks_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_vector_free(
	          &chunks_vector,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunks_vector",
	 chunks_vector );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_io_handle_free(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 chunk_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( records_cache != NULL )
	{
		libfcache_cache_free(
		 &records_cache,
		 NULL );
	}
	if( records_list != NULL )
	{
		libfdata_list_free(
		 &records_list,
		 NULL );
	}
	if( chunks_table != NULL )
	{
		libevtx_chunks_table_free(
		 &chunks_table,
		 NULL );
	}
	if( chunks_cache != NULL )
	{
		libfcache_cache_free(
		 &chunks_cache,
		 NULL );
	}
	if( chunks_vector != NULL )
	{
		libfdata_vector_free(
		 &chunks_vector,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		evtx_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libevtx_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( chunk_data != NULL )
	{
		memory_free(
		 chunk_data );
	}
	return( 0 );
}

/* Tests the libevtx_chunks_table_read_record function with a damaged chunk
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunks_table_read_record_damaged_chunk(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcdata_array_t *array                = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_chunk_t *chunk                 = NULL;
	libevtx_file_t *file                   = NULL;
	libevtx_internal_file_t *internal_file = NULL;
	libevtx_record_t *record               = NULL;
	intptr_t *entry                        = NULL;
	uint8_t *file_data                     = NULL;
	size_t file_size                       = 4096 + 65536;
	int damage                             = 0;
	int restore_result                     = 0;
	int result                             = 0;

	file_data = (uint8_t *) memory_allocate(
	                         file_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = evtx_test_data_build_file_header(
	          file_data,
	          0,
	          0,
	          1,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_data_build_chunk(
	          &( file_data[ 4096 ] ),
	          1,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Damage 0 is a missing records array and damage 1 a missing record,
	 * damage 2 and 3 are the same for the recovered records
	 */
	for( damage = 0;
	     damage < 4;
	     damage++ )
	{
		result = libevtx_file_initialize(
		          &file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libevtx_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBEVTX_OPEN_READ,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		internal_file = (libevtx_internal_file_t *) file;

		result = libfdata_vector_get_element_value_by_index(
		          internal_file->chunks_vector,
		          (intptr_t *) file_io_handle,
		          (libfdata_cache_t *) internal_file->chunks_cache,
		          0,
		          (intptr_t **) &chunk,
		          0,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		array = ( damage < 2 ) ? chunk->records_array : chunk->recovered_records_array;

		if( ( damage % 2 ) == 0 )
		{
			if( damage == 0 )
			{
				chunk->records_array = NULL;
			}
			else
			{
				chunk->recovered_records_array = NULL;
			}
		}
		else
		{
			result = libcdata_array_get_entry_by_index(
			          array,
			          0,
			          &entry,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_array_set_entry_by_index(
			          array,
			          0,
			          NULL,
			          &error );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( damage < 2 )
		{
			result = libevtx_file_get_record_by_index(
			          file,
			          0,
			          &record,
			          &error );
		}
		else
		{
			result = libevtx_file_get_recovered_record_by_index(
			          file,
			          0,
			          &record,
			          &error );
		}
		/* Restore the chunk so that it can be freed
		 */
		if( damage == 0 )
		{
			chunk->records_array = array;
		}
		else if( damage == 2 )
		{
			chunk->recovered_records_array = array;
		}
		else
		{
			restore_result = libcdata_array_set_entry_by_index(
			                  array,
			                  0,
			                  entry,
			                  NULL );

			EVTX_TEST_ASSERT_EQUAL_INT(
			 "restore_result",
			 restore_result,
			 1 );
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "record",
		 record );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libevtx_file_free(
		          &file,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = evtx_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( file != NULL )
	{
		libevtx_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

	EVTX_TEST_RUN(
	 "libevtx_chunks_table_initialize",
	 evtx_test_chunks_table_initialize );

	EVTX_TEST_RUN(
	 "libevtx_chunks_table_free",
	 evtx_test_chunks_table_free );

	EVTX_TEST_RUN(
	 "libevtx_chunks_table_read_record",
	 evtx_test_chunks_table_read_record );

	EVTX_TEST_RUN(
	 "libevtx_chunks_table_read_record_damaged_chunk",
	 evtx_test_chunks_table_read_record_damaged_chunk );

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
