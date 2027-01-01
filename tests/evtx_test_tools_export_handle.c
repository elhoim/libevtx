/*
 * Tools export_handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_data.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../evtxtools/evtxinput.h"
#include "../evtxtools/export_handle.h"
#include "../libevtx/libevtx_record_values.h"
#include "../libevtx/libevtx_record.h"
#include "../libevtx/libevtx_file.h"
#include "../evtxtools/message_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_initialize(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 15;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle   = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle   = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_free(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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

	/* Test regular cases
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_signal_abort(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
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

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_get_event_log_key_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_get_event_log_key_name(
      void )
{
	const char *event_log_key_name  = NULL;
	int result                      = 0;

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_APPLICATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Application",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_INTERNET_EXPLORER );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Internet Explorer",
	          17 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_SECURITY );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Security",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "System",
	          6 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_DFS_REPLICATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "DFS Replication",
	          14 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_HARDWARE_EVENTS );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Hardware Events",
	          15 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_KEY_MANAGEMENT_SERVICE );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Key Management Service",
	          23 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_MEDIA_CENTER );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Media Center",
	          12 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_UNKNOWN );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "(Unknown)",
	          9 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_get_event_level function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_get_event_level(
      void )
{
	const char *event_level_name = NULL;
	int result                   = 0;

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_CRITICAL );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Critical",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_ERROR );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Error",
	          5 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_WARNING );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Warning",
	          7 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_INFORMATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Information",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_VERBOSE );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Verbose",
	          7 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Information",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   (uint8_t) 0xff );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "(Unknown)",
	          9 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_set_export_mode function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_export_mode(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "items" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_ascii_codepage(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_preferred_language_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_preferred_language_identifier(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_preferred_language_identifier(
	          NULL,
	          _SYSTEM_STRING( "1033" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "1033" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with unsupported values
	 */
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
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

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "4294967296" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_event_log_type(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type(
	          NULL,
	          _SYSTEM_STRING( "system" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "security" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "application" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type_from_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_event_log_type_from_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type_from_filename(
	          NULL,
	          _SYSTEM_STRING( "System.evtx" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "System.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "Security.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "Application.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "unsupported.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_software_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_software_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_software_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SOFTWARE" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_software_registry_filename(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_software_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SOFTWARE" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_system_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_system_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_system_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SYSTEM" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_system_registry_filename(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_system_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SYSTEM" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_registry_directory_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_registry_directory_name(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_registry_directory_name(
	          NULL,
	          _SYSTEM_STRING( "registry" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_registry_directory_name(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_registry_directory_name(
	          export_handle,
	          _SYSTEM_STRING( "registry" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_resource_files_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_resource_files_path(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_resource_files_path(
	          NULL,
	          _SYSTEM_STRING( "resources" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_resource_files_path(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_resource_files_path(
	          export_handle,
	          _SYSTEM_STRING( "resources" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_open_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "non_existing_input.evtx" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "non_existing_input.evtx" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_close_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_close_input(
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

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the evtxtools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_copy_from_64_bit_in_decimal(
      void )
{
	libcerror_error_t *error    = NULL;
	uint64_t value_64bit        = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          0,
	          &value_64bit,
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

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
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

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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

	/* Test regular cases
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 123 );

	/* Test error cases with unsupported values
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "unsupported" ),
	          10,
	          &value_64bit,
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

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012345" ),
	          26,
	          &value_64bit,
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

/* Tests the export_handle_print_message function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_message(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_print_message(
	          NULL,
	          NULL,
	          0,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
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

	result = message_string_initialize(
	          &message_string,
	          0x00000001UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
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

	result = message_string_free(
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_message_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	size_t string_index               = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_print_message_string(
	          NULL,
	          string,
	          4,
	          &string_index,
	          &last_character,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message_string(
	          export_handle,
	          NULL,
	          4,
	          &string_index,
	          &last_character,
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

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          NULL,
	          &last_character,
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

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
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

	/* Test regular cases
	 */
	string_index = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "string_index",
	 string_index,
	 (size_t) 4 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_value_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_value_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_print_value_string(
	          NULL,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          4,
	          &last_character,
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

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
	          4,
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

	/* Test regular cases
	 */
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_recovered_records function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_recovered_records(
      void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	libevtx_file_t *file           = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_recovered_records(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_recovered_records(
	          export_handle,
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

	/* Test regular cases
	 */
	result = libevtx_file_initialize(
	          &file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_recovered_records(
	          export_handle,
	          file,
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

	result = libevtx_file_free(
	          &file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( file != NULL )
	{
		libevtx_file_free(
		 &file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests exporting a synthetic EVTX file, records, messages, and value strings
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_file_and_messages(
     void )
{
	system_character_t format_string[ 96 ];
	system_character_t value_string[ 64 ];

	const system_character_t *temp_filename = _SYSTEM_STRING( "evtx_test_export_handle.evtx" );
	const system_character_t *log_filename  = _SYSTEM_STRING( "evtx_test_export_handle.log" );
	uint8_t *synthetic_data                 = NULL;
	FILE *file_stream                       = NULL;
	FILE *notify_stream                     = NULL;
	export_handle_t *export_handle          = NULL;
	libcerror_error_t *error                = NULL;
	libevtx_record_t *record                = NULL;
	log_handle_t *log_handle                = NULL;
	message_string_t *message_string        = NULL;
	size_t string_index                     = 0;
	size_t synthetic_data_size              = 4096 + 65536;
	system_character_t last_character       = 0;
	int result                              = 0;

	/* Write synthetic EVTX file
	 */
	synthetic_data = memory_allocate( synthetic_data_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "synthetic_data",
	 synthetic_data );

	result = evtx_test_data_build_file_header(
	          synthetic_data,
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
	          &( synthetic_data[ 4096 ] ),
	          1,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = fopen(
	               "evtx_test_export_handle.evtx",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite(
	 synthetic_data,
	 1,
	 synthetic_data_size,
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	memory_free(
	 synthetic_data );

	synthetic_data = NULL;

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          log_filename,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_file error cases
	 */
	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_records error cases
	 */
	result = export_handle_export_records(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_records(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record error cases
	 */
	result = export_handle_export_record(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_event_message error cases
	 */
	result = export_handle_export_record_event_message(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "LoadPerf" ),
	          8,
	          NULL,
	          0,
	          0x400003e8UL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open input EVTX file and export in ALL, ITEMS, and RECOVERED modes
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          export_handle,
	          temp_filename,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ITEMS;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_RECOVERED;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ALL;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_message_string with all escape sequences
	 */
	if( system_string_copy(
	     format_string,
	     _SYSTEM_STRING( "A%r% %!%.%b%n%tB\r\n\nC%1" ),
	     23 ) == NULL )
	{
		goto on_error;
	}
	string_index   = 0;
	last_character = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          format_string,
	          22,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_value_string with %%, %0, and parameter overflow
	 */
	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "V%%x %%12%0tail" ),
	     16 ) == NULL )
	{
		goto on_error;
	}
	last_character = 0;

	result = export_handle_print_value_string(
	          export_handle,
	          _SYSTEM_STRING( "no-such.dll" ),
	          11,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "%%99999999999" ),
	     14 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          13,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise export_handle_print_message with a real record and format specifiers
	 */
	result = libevtx_file_get_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	message_string->string_size = 35;
	message_string->string      = system_string_allocate(
	                               message_string->string_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string->string",
	 message_string->string );

	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "M %% %1 %2!s! %12 %r%b%n%t\r\n\n%0end" ),
	     35 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unsupported conversion specifier (%z)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %z" ),
	     7 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 7;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported format specifier (!d!)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %1!d!x" ),
	     11 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 11;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = message_string_free(
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "evtx_test_export_handle.evtx" );
	remove(
	 "evtx_test_export_handle.log" );

	return( 1 );

on_error:
	if( synthetic_data != NULL )
	{
		memory_free(
		 synthetic_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "evtx_test_export_handle.evtx" );
	remove(
	 "evtx_test_export_handle.log" );

	return( 0 );
}

/* Tests the export_handle_export_record_event_message function with the registry open
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_event_message_with_registry(
     void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	libevtx_file_t *evtx_file        = NULL;
	libevtx_record_t *record         = NULL;
	uint8_t *synthetic_data           = NULL;
	uint8_t *registry_file_data       = NULL;
	FILE *file_stream                = NULL;
	FILE *notify_stream              = NULL;
	FILE *registry_file_stream        = NULL;
	size_t synthetic_data_size        = 4096 + 65536;
	size_t fwrite_count               = 0;
	size_t registry_file_data_size    = 0;
	size_t registry_fwrite_count      = 0;
	int fclose_result                = 0;
	int registry_fclose_result        = 0;
	int result                       = 0;

	/* Build a synthetic EVTX file
	 */
	synthetic_data = memory_allocate(
	                  synthetic_data_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "synthetic_data",
	 synthetic_data );

	result = evtx_test_data_build_file_header(
	          synthetic_data,
	          0,
	          0,
	          1,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_data_build_chunk(
	          &( synthetic_data[ 4096 ] ),
	          1,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_export_handle_registry.evtx",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                synthetic_data,
	                1,
	                synthetic_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 synthetic_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 synthetic_data );

	synthetic_data = NULL;

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->notify_stream = notify_stream;

	/* Write the synthetic registry file
	 */
	registry_file_data = evtx_test_data_generate_registry_file(
	                      &registry_file_data_size,
	                      &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_data",
	 registry_file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	registry_file_stream = fopen(
	                        "evtx_test_tools_export_handle_registry.hive",
	                        "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_stream",
	 registry_file_stream );

	registry_fwrite_count = fwrite(
	                         registry_file_data,
	                         1,
	                         registry_file_data_size,
	                         registry_file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "registry_fwrite_count",
	 registry_fwrite_count,
	 registry_file_data_size );

	registry_fclose_result = fclose(
	                          registry_file_stream );

	registry_file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "registry_fclose_result",
	 registry_fclose_result,
	 0 );

	memory_free(
	 registry_file_data );

	registry_file_data = NULL;

	result = message_handle_set_software_registry_filename(
	          export_handle->message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_export_handle_registry.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          export_handle->message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_export_handle_registry.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_input(
	          export_handle->message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Open the synthetic EVTX file and retrieve a record
	 */
	result = libevtx_file_initialize(
	          &evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "evtx_file",
	 evtx_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_open(
	          evtx_file,
	          "evtx_test_tools_export_handle_registry.evtx",
	          LIBEVTX_OPEN_READ,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "evtx_file",
	 evtx_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_get_record_by_index(
	          evtx_file,
	          0,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test exporting the event message with the registry open; the message
	 * file names refer to resource files that are not available, so the
	 * export fails
	 */
	result = export_handle_export_record_event_message(
	          export_handle,
	          record,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          0x400003e8UL,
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

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_close(
	          evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_free(
	          &evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          export_handle->message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	remove(
	 "evtx_test_tools_export_handle_registry.evtx" );

	remove(
	 "evtx_test_tools_export_handle_registry.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( synthetic_data != NULL )
	{
		memory_free(
		 synthetic_data );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( evtx_file != NULL )
	{
		libevtx_file_close(
		 evtx_file,
		 NULL );

		libevtx_file_free(
		 &evtx_file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_export_handle_registry.evtx" );

	remove(
	 "evtx_test_tools_export_handle_registry.hive" );

	return( 0 );
}

/* Tests the export_handle_guid_string_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_guid_string_copy_to_byte_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_guid_string_copy_to_byte_stream(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_resource_file_get_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_resource_file_get_template_definition(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_resource_file_get_template_definition(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

/* Tests the export_handle_export_record_text function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_text(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_export_record_text(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_export_record_xml function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_xml(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_export_record_xml(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_print_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_print_string(
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_format function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_export_format(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_format(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Writes generated data to a file
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_export_handle_write_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( ( write_count == data_size ) ? 1 : 0 );
}

/* Writes a synthetic EVTX file with one chunk, that has a record and a recovered record
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_export_handle_write_evtx_file(
            const char *filename )
{
	libcerror_error_t *error = NULL;
	uint8_t *file_data       = NULL;
	size_t file_data_size    = 4096 + 65536;
	int result               = 0;

	file_data = (uint8_t *) memory_allocate(
	                         file_data_size );

	if( file_data == NULL )
	{
		return( 0 );
	}
	result = evtx_test_data_build_file_header(
	          file_data,
	          0,
	          0,
	          1,
	          0,
	          &error );

	if( result == 1 )
	{
		result = evtx_test_data_build_chunk(
		          &( file_data[ 4096 ] ),
		          1,
		          NULL,
		          NULL,
		          &error );
	}
	if( result == 1 )
	{
		result = evtx_test_tools_export_handle_write_file(
		          filename,
		          file_data,
		          file_data_size );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	memory_free(
	 file_data );

	return( result );
}

/* The files that are needed to export a record with its message
 */
static const char *evtx_test_tools_export_handle_filenames[ 5 ] = {
	"evtx_test_resource_file.dll",
	"evtx_test_message_file.dll",
	"evtx_test_event_message_file.dll",
	"evtx_test_export.hive",
	"evtx_test_export.evtx" };

/* Replaces an ASCII string in data by another string of the same length
 * Returns the number of replaced strings or -1 on error
 */
static int evtx_test_tools_export_handle_replace_string(
            uint8_t *data,
            size_t data_size,
            const char *string,
            const char *replacement_string )
{
	size_t data_offset         = 0;
	size_t string_length       = 0;
	int number_of_replacements = 0;

	string_length = narrow_string_length(
	                 string );

	for( data_offset = 0;
	     ( data_offset + string_length ) <= data_size;
	     data_offset++ )
	{
		if( memory_compare(
		     &( data[ data_offset ] ),
		     string,
		     string_length ) == 0 )
		{
			if( memory_copy(
			     &( data[ data_offset ] ),
			     replacement_string,
			     string_length ) == NULL )
			{
				return( -1 );
			}
			number_of_replacements++;
		}
	}
	return( number_of_replacements );
}

/* Generates a PE file without a MUI resource and with a WEVT template without template items,
 * that has a message string with the message identifier of the WEVT event
 * Returns a pointer to the file data or NULL on error
 */
static uint8_t *evtx_test_tools_export_handle_generate_pe_file(
                 size_t *file_data_size,
                 libcerror_error_t **error )
{
	uint8_t *file_data = NULL;

	file_data = evtx_test_data_generate_pe_file(
	             file_data_size,
	             error );

	if( file_data == NULL )
	{
		return( NULL );
	}
	/* Change the name of the MUI resource
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0122 ] ),
	 (uint32_t) 0x00550058UL );

	/* Clear the number of descriptors, number of names and template items offset
	 */
	if( memory_set(
	     &( file_data[ 0x0200 + 0x0220 + 0x00a0 ] ),
	     0,
	     12 ) == NULL )
	{
		memory_free(
		 file_data );

		return( NULL );
	}
	/* Change the first and last message identifier of the message table
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0444 ] ),
	 (uint32_t) 0xb0010001UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0200 + 0x0448 ] ),
	 (uint32_t) 0xb0010001UL );

	return( file_data );
}

/* Writes the files that are needed to export a record with its message
 * If use_wevt_provider is not 0 the publisher in the registry file has the identifier of the WEVT provider
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_export_handle_write_files(
            int use_wevt_provider )
{
	libcerror_error_t *error       = NULL;
	uint8_t *pe_file_data          = NULL;
	uint8_t *registry_file_data    = NULL;
	size_t pe_file_data_size       = 0;
	size_t registry_file_data_size = 0;
	int file_index                 = 0;
	int result                     = 0;

	pe_file_data = evtx_test_tools_export_handle_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	registry_file_data = evtx_test_data_generate_registry_file(
	                      &registry_file_data_size,
	                      &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_data",
	 registry_file_data );

	/* The messages in the message files have no parameters
	 */
	result = evtx_test_tools_export_handle_replace_string(
	          registry_file_data,
	          registry_file_data_size,
	          "ParameterFileName",
	          "UnusedFileNameOne" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_replace_string(
	          registry_file_data,
	          registry_file_data_size,
	          "ParameterMessageFile",
	          "UnusedFileNameNumber" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( use_wevt_provider != 0 )
	{
		result = evtx_test_tools_export_handle_replace_string(
		          registry_file_data,
		          registry_file_data_size,
		          "{11111111-1111-1111-1111-111111111111}",
		          "{67883bbc-d592-4d02-8e29-66907fcb07d6}" );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	for( file_index = 0;
	     file_index < 4;
	     file_index++ )
	{
		result = evtx_test_tools_export_handle_write_file(
		          evtx_test_tools_export_handle_filenames[ file_index ],
		          ( file_index < 3 ) ? pe_file_data : registry_file_data,
		          ( file_index < 3 ) ? pe_file_data_size : registry_file_data_size );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = evtx_test_tools_export_handle_write_evtx_file(
	          evtx_test_tools_export_handle_filenames[ 4 ] );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 registry_file_data );

	memory_free(
	 pe_file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file_data != NULL )
	{
		memory_free(
		 registry_file_data );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	return( 0 );
}

/* Removes the files that are needed to export a record with its message
 */
static void evtx_test_tools_export_handle_remove_files(
             void )
{
	int file_index = 0;

	for( file_index = 0;
	     file_index < 5;
	     file_index++ )
	{
		remove(
		 evtx_test_tools_export_handle_filenames[ file_index ] );
	}
}

/* Opens an export handle with the registry and EVTX file
 * Returns 1 if successful or -1 on error
 */
static int evtx_test_tools_export_handle_open(
            export_handle_t **export_handle,
            FILE *notify_stream,
            libcerror_error_t **error )
{
	if( export_handle_initialize(
	     export_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	( *export_handle )->notify_stream = notify_stream;

	if( ( export_handle_set_event_log_type(
	       *export_handle,
	       _SYSTEM_STRING( "system" ),
	       error ) != 1 )
	 || ( message_handle_set_software_registry_filename(
	       ( *export_handle )->message_handle,
	       _SYSTEM_STRING( "evtx_test_export.hive" ),
	       error ) != 1 )
	 || ( message_handle_set_system_registry_filename(
	       ( *export_handle )->message_handle,
	       _SYSTEM_STRING( "evtx_test_export.hive" ),
	       error ) != 1 )
	 || ( export_handle_open_input(
	       *export_handle,
	       _SYSTEM_STRING( "evtx_test_export.evtx" ),
	       error ) != 1 ) )
	{
		export_handle_free(
		 export_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Exports the records of the synthetic EVTX file with messages from the registry and resource files
 * Returns 1 if successful or -1 on error
 */
static int evtx_test_tools_export_handle_export(
            const system_character_t *export_format,
            FILE *notify_stream,
            libcerror_error_t **error )
{
	export_handle_t *export_handle = NULL;
	libevtx_record_t *record       = NULL;
	int result                     = 0;

	result = evtx_test_tools_export_handle_open(
	          &export_handle,
	          notify_stream,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = export_handle_set_export_format(
	          export_handle,
	          export_format,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	export_handle->export_mode = EXPORT_MODE_ALL;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libevtx_file_get_recovered_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = export_handle_export_record_event_message(
	          export_handle,
	          record,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          0x00000001UL,
	          NULL,
	          error );

	if( result == -1 )
	{
		goto on_error;
	}
	result = libevtx_record_free(
	          &record,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = export_handle_close_input(
	          export_handle,
	          error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = export_handle_free(
	          &export_handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( -1 );
}

/* Reads the contents of the notify stream into a string
 * Returns the number of bytes read
 */
static size_t evtx_test_tools_export_handle_read_stream(
               FILE *stream,
               char *string,
               size_t string_size )
{
	size_t read_count = 0;

	rewind(
	 stream );

	read_count = fread(
	              string,
	              1,
	              string_size - 1,
	              stream );

	string[ read_count ] = 0;

	return( read_count );
}

/* Tests exporting with failing memory functions
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_export_handle_export_with_failures(
            const system_character_t *export_format,
            const char *expected_output )
{
	char output[ 2048 ];

	libcerror_error_t *error  = NULL;
	FILE *notify_stream       = NULL;
	size_t read_count         = 0;
	int result                = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail = NULL;
	int function_index        = 0;
	int test_number           = 0;
	int triggered             = 0;
#endif

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = evtx_test_tools_export_handle_export(
	          export_format,
	          notify_stream,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = evtx_test_tools_export_handle_read_stream(
	              notify_stream,
	              output,
	              2048 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "expected_output",
	 narrow_string_search_string(
	  output,
	  expected_output,
	  read_count ) );

#if defined( HAVE_EVTX_TEST_MEMORY )
	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		attempts_before_fail = ( function_index == 0 ) ? &evtx_test_malloc_attempts_before_fail :
		                       ( function_index == 1 ) ? &evtx_test_realloc_attempts_before_fail :
		                                                 &evtx_test_memcpy_attempts_before_fail;
		test_number          = 0;

		do
		{
			*attempts_before_fail = test_number++;

			result = evtx_test_tools_export_handle_export(
			          export_format,
			          notify_stream,
			          &error );

			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			/* Some allocation failures are tolerated
			 */
			if( result != 1 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "triggered",
				 triggered,
				 1 );

				EVTX_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		while( triggered != 0 );
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	fclose(
	 notify_stream );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Checks the output of printing a string or a value string that can contain a parameter
 * If parameter_filename is NULL the string is printed without expanding parameters
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_export_handle_check_printed_string(
            export_handle_t *export_handle,
            const system_character_t *parameter_filename,
            size_t parameter_filename_length,
            system_character_t *string,
            size_t string_length,
            int expected_result,
            const char *expected_output,
            size_t expected_output_size )
{
	char output[ 1024 ];

	libcerror_error_t *error          = NULL;
	FILE *notify_stream               = NULL;
	FILE *previous_notify_stream      = NULL;
	system_character_t last_character = 0;
	size_t read_count                 = 0;
	int result                        = 0;

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	previous_notify_stream       = export_handle->notify_stream;
	export_handle->notify_stream = notify_stream;

	if( parameter_filename == NULL )
	{
		result = export_handle_print_string(
		          export_handle,
		          string,
		          string_length,
		          &error );
	}
	else
	{
		result = export_handle_print_value_string(
		          export_handle,
		          parameter_filename,
		          parameter_filename_length,
		          string,
		          string_length,
		          &last_character,
		          &error );
	}
	export_handle->notify_stream = previous_notify_stream;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	if( expected_result == -1 )
	{
		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = evtx_test_tools_export_handle_read_stream(
	              notify_stream,
	              output,
	              1024 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "read_count",
	 read_count,
	 expected_output_size );

	result = memory_compare(
	          output,
	          expected_output,
	          expected_output_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fclose(
	 notify_stream );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Tests the values printed by the export handle
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_printed_values(
     void )
{
	system_character_t long_string[ 300 ];
	char expected_long_string[ 300 ];

	uint8_t identifier[ 16 ] = {
		0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d, 0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6 };

	export_handle_t *export_handle                     = NULL;
	libcerror_error_t *error                           = NULL;
	libevtx_template_definition_t *template_definition = NULL;
	resource_file_t *resource_file                     = NULL;
	uint8_t *pe_file_data                              = NULL;
	size_t character_index                             = 0;
	size_t pe_file_data_size                           = 0;
	uint64_t value_64bit                               = 0;
	int result                                         = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The system root path is normally read from the registry, it is freed by the message handle
	 */
	export_handle->message_handle->system_root_path = system_string_allocate(
	                                                   11 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "system_root_path",
	 export_handle->message_handle->system_root_path );

	if( system_string_copy(
	     export_handle->message_handle->system_root_path,
	     _SYSTEM_STRING( "C:\\Windows" ),
	     11 ) == NULL )
	{
		goto on_error;
	}
	export_handle->message_handle->system_root_path_size = 11;

	/* Test signed decimal values
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-2" ),
	          3,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0xfffffffffffffffeULL );

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+1234567890" ),
	          12,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 1234567890UL );

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "42" ),
	          3,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	/* Test that a string with only a new line is ignored and that \r characters are removed
	 */
	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "\n" ),
	          1,
	          1,
	          "",
	          0 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "a\r\nb" ),
	          4,
	          1,
	          "a\nb",
	          3 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test that a string ends at an end-of-string character
	 */
	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "\n" ),
	          2,
	          1,
	          "",
	          0 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "ab\0cd" ),
	          5,
	          1,
	          "ab",
	          2 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a string that is longer than the internal output buffer
	 */
	for( character_index = 0;
	     character_index < 299;
	     character_index++ )
	{
		long_string[ character_index ]          = (system_character_t) 'a';
		expected_long_string[ character_index ] = 'a';
	}
	long_string[ 299 ]          = 0;
	expected_long_string[ 299 ] = 0;

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          NULL,
	          0,
	          long_string,
	          299,
	          1,
	          expected_long_string,
	          299 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a parameter that is expanded from a parameter file and one that is not found
	 */
	pe_file_data = evtx_test_data_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	/* Change the name of the MUI resource, the parameter file has no MUI resource
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( pe_file_data[ 0x0200 + 0x0122 ] ),
	 (uint32_t) 0x00550058UL );

	result = evtx_test_tools_export_handle_write_file(
	          "evtx_test_parameter_file.dll",
	          pe_file_data,
	          pe_file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          _SYSTEM_STRING( "evtx_test_parameter_file.dll" ),
	          28,
	          _SYSTEM_STRING( "P=%%1" ),
	          5,
	          1,
	          "P=A test value\n",
	          15 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          _SYSTEM_STRING( "evtx_test_parameter_file.dll" ),
	          28,
	          _SYSTEM_STRING( "P=%%2" ),
	          5,
	          1,
	          "P=%%2",
	          5 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a resource file with a damaged WEVT template manifest
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( pe_file_data[ 0x0200 + 0x0220 ] ),
	 (uint32_t) 0 );

	result = evtx_test_tools_export_handle_write_file(
	          "evtx_test_manifest.dll",
	          pe_file_data,
	          pe_file_data_size );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_manifest.dll" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_resource_file_get_template_definition(
	          export_handle,
	          resource_file,
	          identifier,
	          16,
	          1,
	          &template_definition,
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

	EVTX_TEST_ASSERT_IS_NULL(
	 "template_definition",
	 template_definition );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a parameter file that is not a PE file
	 */
	result = evtx_test_tools_export_handle_write_file(
	          "evtx_test_garbage.dll",
	          (uint8_t *) "garbage",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_check_printed_string(
	          export_handle,
	          _SYSTEM_STRING( "evtx_test_garbage.dll" ),
	          21,
	          _SYSTEM_STRING( "P=%%1" ),
	          5,
	          -1,
	          "P=",
	          2 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "evtx_test_garbage.dll" );

	remove(
	 "evtx_test_manifest.dll" );

	remove(
	 "evtx_test_parameter_file.dll" );

	memory_free(
	 pe_file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( template_definition != NULL )
	{
		libevtx_template_definition_free(
		 &template_definition,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "evtx_test_garbage.dll" );

	remove(
	 "evtx_test_manifest.dll" );

	remove(
	 "evtx_test_parameter_file.dll" );

	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	return( 0 );
}

/* Exports the event message of a provider that has a WEVT event in its resource file
 * Returns 1 if successful or -1 on error
 */
static int evtx_test_tools_export_handle_export_provider_message(
            FILE *notify_stream,
            int use_template_definition,
            libcerror_error_t **error )
{
	export_handle_t *export_handle = NULL;
	libevtx_record_t *record       = NULL;
	int result                     = 0;

	result = evtx_test_tools_export_handle_open(
	          &export_handle,
	          notify_stream,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	export_handle->use_template_definition = use_template_definition;
	export_handle->verbose                 = 1;

	result = libevtx_file_get_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = export_handle_export_record_event_message(
	          export_handle,
	          record,
	          _SYSTEM_STRING( "{67883bbc-d592-4d02-8e29-66907fcb07d6}" ),
	          38,
	          NULL,
	          0,
	          0x00000001UL,
	          NULL,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libevtx_record_free(
	          &record,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = export_handle_close_input(
	          export_handle,
	          error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = export_handle_free(
	          &export_handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( -1 );
}

/* Tests exporting the event message of a provider that has a WEVT event in its resource file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_event_message_with_provider(
     void )
{
	char output[ 2048 ];

	libcerror_error_t *error = NULL;
	FILE *notify_stream      = NULL;
	size_t read_count        = 0;
	int result               = 0;

	result = evtx_test_tools_export_handle_write_files(
	          1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = evtx_test_tools_export_handle_export_provider_message(
	          notify_stream,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = evtx_test_tools_export_handle_read_stream(
	              notify_stream,
	              output,
	              2048 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource file",
	 narrow_string_search_string(
	  output,
	  "Resource file(s)\t\t: evtx_test_resource_file.dll\n",
	  read_count ) );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message file",
	 narrow_string_search_string(
	  output,
	  "Message file(s)\t\t\t: evtx_test_message_file.dll\n",
	  read_count ) );

	/* The message identifier is retrieved from the WEVT event with identifier 1
	 */
	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message identifier",
	 narrow_string_search_string(
	  output,
	  "Message identifier\t\t: 0xb0010001\n",
	  read_count ) );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "first string",
	 narrow_string_search_string(
	  output,
	  "String: 1\t\t\t: FirstValue\n",
	  read_count ) );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message",
	 narrow_string_search_string(
	  output,
	  "A test value",
	  read_count ) );

	fclose(
	 notify_stream );

	evtx_test_tools_export_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	evtx_test_tools_export_handle_remove_files();

	return( 0 );
}

/* Tests exporting records with messages, also with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_memory_failures(
     void )
{
	int result = 0;

	result = evtx_test_tools_export_handle_write_files(
	          0 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_export_with_failures(
	          _SYSTEM_STRING( "text" ),
	          "Event number\t\t\t: 1\n" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_tools_export_handle_export_with_failures(
	          _SYSTEM_STRING( "xml" ),
	          "<EventID Qualifiers=\"16384\">1000</EventID>" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	evtx_test_tools_export_handle_remove_files();

	return( 1 );

on_error:
	evtx_test_tools_export_handle_remove_files();

	return( 0 );
}

/* Tests the error cases of the export handle functions with missing values
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_argument_errors(
     void )
{
	uint8_t byte_stream[ 16 ];

	export_handle_t *export_handle   = NULL;
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_format(
	          export_handle,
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

	result = export_handle_set_ascii_codepage(
	          export_handle,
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

	result = export_handle_guid_string_copy_to_byte_stream(
	          export_handle,
	          _SYSTEM_STRING( "{not-a-guid}" ),
	          12,
	          byte_stream,
	          16,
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

	result = export_handle_guid_string_copy_to_byte_stream(
	          export_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          38,
	          byte_stream,
	          4,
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

	result = export_handle_resource_file_get_template_definition(
	          export_handle,
	          NULL,
	          byte_stream,
	          16,
	          1,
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

	result = export_handle_print_string(
	          export_handle,
	          NULL,
	          1,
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

	result = export_handle_print_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          (size_t) SSIZE_MAX + 1,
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

	result = export_handle_export_record_xml(
	          export_handle,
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

	/* Test exporting the records of an input file that was not opened
	 */
	result = export_handle_export_records(
	          export_handle,
	          export_handle->input_file,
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

	export_handle->export_mode = EXPORT_MODE_ITEMS;

	result = export_handle_export_file(
	          export_handle,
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

	export_handle->export_mode = EXPORT_MODE_RECOVERED;

	result = export_handle_export_file(
	          export_handle,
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

	/* Test opening the input when it is already open
	 */
	export_handle->input_is_open = 1;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "missing.evtx" ),
	          &error );

	export_handle->input_is_open = 0;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test an unsupported ASCII codepage, which is set before the file is opened
	 */
	export_handle->ascii_codepage = -1;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "missing.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Test a missing message handle
	 */
	message_handle                = export_handle->message_handle;
	export_handle->message_handle = NULL;

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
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

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "1033" ),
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

	export_handle->input_is_open = 1;

	result = export_handle_close_input(
	          export_handle,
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

	export_handle->message_handle = message_handle;
	message_handle                = NULL;

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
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
	if( message_handle != NULL )
	{
		export_handle->message_handle = message_handle;
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if !defined( LIBEVTX_DLL_IMPORT )

/* Tests exporting a record of which a single value cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_text_missing_values(
     void )
{
	export_handle_t *export_handle               = NULL;
	libcerror_error_t *error                     = NULL;
	libevtx_record_t *record                     = NULL;
	libevtx_record_values_t *record_values       = NULL;
	libfwevt_xml_document_t *empty_document      = NULL;
	libfwevt_xml_document_t *xml_document        = NULL;
	libfwevt_xml_tag_t *event_identifier_xml_tag = NULL;
	libfwevt_xml_tag_t *provider_xml_tag         = NULL;
	libfwevt_xml_value_t **cached_value          = NULL;
	libfwevt_xml_value_t *value                  = NULL;
	message_string_t *message_string             = NULL;
	FILE *notify_stream                          = NULL;
	int entry_index                              = 0;
	int result                                   = 0;
	int value_index                              = 0;

	result = evtx_test_tools_export_handle_write_evtx_file(
	          "evtx_test_record.evtx" );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "evtx_test_record.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_file_get_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exporting the record once caches the values in the record values
	 */
	result = export_handle_export_record_text(
	          export_handle,
	          record,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	record_values = ( (libevtx_internal_record_t *) record )->record_values;
	xml_document  = record_values->xml_document;

	result = libfwevt_xml_document_initialize(
	          &empty_document,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Without the cached value it is looked up in the XML document, which is empty
	 */
	record_values->xml_document = empty_document;

	for( value_index = 0;
	     value_index < 9;
	     value_index++ )
	{
		switch( value_index )
		{
			case 0:
				cached_value = &( record_values->time_created_value );
				break;

			case 1:
				cached_value = &( record_values->version_value );
				break;

			case 2:
				cached_value = &( record_values->level_value );
				break;

			case 3:
				cached_value = &( record_values->user_security_identifier_value );
				break;

			case 4:
				cached_value = &( record_values->computer_value );
				break;

			case 5:
				cached_value = &( record_values->provider_identifier_value );
				break;

			case 6:
				cached_value = &( record_values->provider_name_value );
				break;

			case 7:
				cached_value = &( record_values->channel_value );
				break;

			default:
				cached_value = NULL;
				break;
		}
		if( cached_value != NULL )
		{
			value         = *cached_value;
			*cached_value = NULL;
		}
		else
		{
			/* The event identifier is cached as an XML tag
			 */
			event_identifier_xml_tag                = record_values->event_identifier_xml_tag;
			record_values->event_identifier_xml_tag = NULL;
		}
		/* The provider values are looked up when the provider XML tag is not cached
		 */
		provider_xml_tag = record_values->provider_xml_tag;

		if( ( value_index == 5 )
		 || ( value_index == 6 ) )
		{
			record_values->provider_xml_tag = NULL;
		}
		result = export_handle_export_record_text(
		          export_handle,
		          record,
		          NULL,
		          &error );

		record_values->provider_xml_tag = provider_xml_tag;

		if( cached_value != NULL )
		{
			*cached_value = value;
		}
		else
		{
			record_values->event_identifier_xml_tag = event_identifier_xml_tag;
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	record_values->xml_document = xml_document;

	result = libfwevt_xml_document_free(
	          &empty_document,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a record without record values
	 */
	( (libevtx_internal_record_t *) record )->record_values = NULL;

	result = export_handle_export_record_text(
	          export_handle,
	          record,
	          NULL,
	          &error );

	( (libevtx_internal_record_t *) record )->record_values = record_values;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a record with a string that is missing
	 */
	result = libcdata_array_empty(
	          record_values->strings_array,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_append_entry(
	          record_values->strings_array,
	          &entry_index,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_record_text(
	          export_handle,
	          record,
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

	/* Test printing a message that refers to the missing string
	 */
	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	message_string->string = system_string_allocate(
	                          3 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string->string",
	 message_string->string );

	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "%1" ),
	     3 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 3;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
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

	result = message_string_free(
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	remove(
	 "evtx_test_record.evtx" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record_values != NULL )
	{
		record_values->xml_document = xml_document;
	}
	if( empty_document != NULL )
	{
		libfwevt_xml_document_free(
		 &empty_document,
		 NULL );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "evtx_test_record.evtx" );

	return( 0 );
}

/* Tests the export_handle_signal_abort function when parts of the export handle are missing
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_damaged_state(
     void )
{
	export_handle_t *export_handle         = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_internal_file_t *internal_file = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	message_handle_t *message_handle       = NULL;
	int result                             = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal abort without a message handle and with an input file without an IO handle
	 */
	message_handle                = export_handle->message_handle;
	export_handle->message_handle = NULL;

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	export_handle->message_handle = message_handle;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file            = (libevtx_internal_file_t *) export_handle->input_file;
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	internal_file->io_handle = io_handle;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests exporting with a template definition, also with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_with_template_definition(
     void )
{
	char output[ 2048 ];

	libcerror_error_t *error  = NULL;
	FILE *notify_stream       = NULL;
	size_t read_count         = 0;
	int result                = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int *attempts_before_fail = NULL;
	int function_index        = 0;
	int test_number           = 0;
	int triggered             = 0;
#endif

	result = evtx_test_tools_export_handle_write_files(
	          1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = evtx_test_tools_export_handle_export_provider_message(
	          notify_stream,
	          1,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = evtx_test_tools_export_handle_read_stream(
	              notify_stream,
	              output,
	              2048 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message",
	 narrow_string_search_string(
	  output,
	  "A test value",
	  read_count ) );

#if defined( HAVE_EVTX_TEST_MEMORY )
	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		attempts_before_fail = ( function_index == 0 ) ? &evtx_test_malloc_attempts_before_fail :
		                       ( function_index == 1 ) ? &evtx_test_realloc_attempts_before_fail :
		                                                 &evtx_test_memcpy_attempts_before_fail;
		test_number          = 0;

		do
		{
			*attempts_before_fail = test_number++;

			result = evtx_test_tools_export_handle_export_provider_message(
			          notify_stream,
			          1,
			          &error );

			triggered             = ( *attempts_before_fail == -1 );
			*attempts_before_fail = -1;

			/* Some allocation failures are tolerated
			 */
			if( result != 1 )
			{
				EVTX_TEST_ASSERT_EQUAL_INT(
				 "triggered",
				 triggered,
				 1 );

				EVTX_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		while( triggered != 0 );
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	fclose(
	 notify_stream );

	evtx_test_tools_export_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	evtx_test_tools_export_handle_remove_files();

	return( 0 );
}

#endif /* !defined( LIBEVTX_DLL_IMPORT ) */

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

	EVTX_TEST_RUN(
	 "export_handle_initialize",
	 evtx_test_tools_export_handle_initialize );

	EVTX_TEST_RUN(
	 "export_handle_free",
	 evtx_test_tools_export_handle_free );

	EVTX_TEST_RUN(
	 "export_handle_signal_abort",
	 evtx_test_tools_export_handle_signal_abort );

	EVTX_TEST_RUN(
	 "export_handle_get_event_log_key_name",
	 evtx_test_tools_export_handle_get_event_log_key_name );

	EVTX_TEST_RUN(
	 "export_handle_get_event_level",
	 evtx_test_tools_export_handle_get_event_level );

	EVTX_TEST_RUN(
	 "evtxtools_system_string_copy_from_64_bit_in_decimal",
	 evtx_test_tools_export_handle_copy_from_64_bit_in_decimal );

	EVTX_TEST_RUN(
	 "export_handle_set_export_mode",
	 evtx_test_tools_export_handle_set_export_mode );

	EVTX_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 evtx_test_tools_export_handle_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "export_handle_set_preferred_language_identifier",
	 evtx_test_tools_export_handle_set_preferred_language_identifier );

	EVTX_TEST_RUN(
	 "export_handle_set_event_log_type",
	 evtx_test_tools_export_handle_set_event_log_type );

	EVTX_TEST_RUN(
	 "export_handle_set_event_log_type_from_filename",
	 evtx_test_tools_export_handle_set_event_log_type_from_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_software_registry_filename",
	 evtx_test_tools_export_handle_set_software_registry_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_system_registry_filename",
	 evtx_test_tools_export_handle_set_system_registry_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_registry_directory_name",
	 evtx_test_tools_export_handle_set_registry_directory_name );

	EVTX_TEST_RUN(
	 "export_handle_set_resource_files_path",
	 evtx_test_tools_export_handle_set_resource_files_path );

	EVTX_TEST_RUN(
	 "export_handle_open_input",
	 evtx_test_tools_export_handle_open_input );

	EVTX_TEST_RUN(
	 "export_handle_close_input",
	 evtx_test_tools_export_handle_close_input );

	EVTX_TEST_RUN(
	 "export_handle_print_message",
	 evtx_test_tools_export_handle_print_message );

	EVTX_TEST_RUN(
	 "export_handle_print_message_string",
	 evtx_test_tools_export_handle_print_message_string );

	EVTX_TEST_RUN(
	 "export_handle_print_value_string",
	 evtx_test_tools_export_handle_print_value_string );

	EVTX_TEST_RUN(
	 "export_handle_export_recovered_records",
	 evtx_test_tools_export_handle_export_recovered_records );

	EVTX_TEST_RUN(
	 "export_handle_export_file_and_messages",
	 evtx_test_tools_export_handle_export_file_and_messages );

	EVTX_TEST_RUN(
	 "export_handle_export_record_event_message_with_registry",
	 evtx_test_tools_export_handle_export_record_event_message_with_registry );

	EVTX_TEST_RUN(
	 "export_handle_guid_string_copy_to_byte_stream",
	 evtx_test_tools_export_handle_guid_string_copy_to_byte_stream );

	EVTX_TEST_RUN(
	 "export_handle_resource_file_get_template_definition",
	 evtx_test_tools_export_handle_resource_file_get_template_definition );

	EVTX_TEST_RUN(
	 "export_handle_export_record_text",
	 evtx_test_tools_export_handle_export_record_text );

	EVTX_TEST_RUN(
	 "export_handle_export_record_xml",
	 evtx_test_tools_export_handle_export_record_xml );

	EVTX_TEST_RUN(
	 "export_handle_print_string",
	 evtx_test_tools_export_handle_print_string );

	EVTX_TEST_RUN(
	 "export_handle_set_export_format",
	 evtx_test_tools_export_handle_set_export_format );

	EVTX_TEST_RUN(
	 "export_handle_export_memory_failures",
	 evtx_test_tools_export_handle_export_memory_failures );

	EVTX_TEST_RUN(
	 "export_handle_argument_errors",
	 evtx_test_tools_export_handle_argument_errors );

	EVTX_TEST_RUN(
	 "export_handle_printed_values",
	 evtx_test_tools_export_handle_printed_values );

	EVTX_TEST_RUN(
	 "export_handle_export_record_event_message_with_provider",
	 evtx_test_tools_export_handle_export_record_event_message_with_provider );

#if !defined( LIBEVTX_DLL_IMPORT )

	EVTX_TEST_RUN(
	 "export_handle_export_record_text_missing_values",
	 evtx_test_tools_export_handle_export_record_text_missing_values );

	EVTX_TEST_RUN(
	 "export_handle_damaged_state",
	 evtx_test_tools_export_handle_damaged_state );

	EVTX_TEST_RUN(
	 "export_handle_export_record_with_template_definition",
	 evtx_test_tools_export_handle_export_record_with_template_definition );

#endif /* !defined( LIBEVTX_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
