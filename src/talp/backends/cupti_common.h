/*********************************************************************************/
/*  Copyright 2009-2026 Barcelona Supercomputing Center                          */
/*                                                                               */
/*  This file is part of the DLB library.                                        */
/*                                                                               */
/*  DLB is free software: you can redistribute it and/or modify                  */
/*  it under the terms of the GNU Lesser General Public License as published by  */
/*  the Free Software Foundation, either version 3 of the License, or            */
/*  (at your option) any later version.                                          */
/*                                                                               */
/*  DLB is distributed in the hope that it will be useful,                       */
/*  but WITHOUT ANY WARRANTY; without even the implied warranty of               */
/*  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                */
/*  GNU Lesser General Public License for more details.                          */
/*                                                                               */
/*  You should have received a copy of the GNU Lesser General Public License     */
/*  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                */
/*********************************************************************************/

#ifndef DLB_CUPTI_COMMON_H
#define DLB_CUPTI_COMMON_H

#define CHECK_CUPTI(call)                                                       \
    do {                                                                        \
        CUptiResult _status = (call);                                           \
        if (_status != CUPTI_SUCCESS) {                                         \
            const char *_error_string;                                          \
            cuptiGetResultString(_status, &_error_string);                      \
            PLUGIN_ERROR(                                                       \
                    "%s:%d: Function %s failed with error (%d): %s.\n",         \
                    __FILE__, __LINE__, #call, _status, _error_string);         \
                                                                                \
            return DLB_BACKEND_ERROR;                                           \
        }                                                                       \
  } while (0)

#define CHECK_WARN_CUPTI(call)                                                  \
    do {                                                                        \
        CUptiResult _status = (call);                                           \
        if (_status != CUPTI_SUCCESS) {                                         \
            const char *_error_string;                                          \
            cuptiGetResultString(_status, &_error_string);                      \
            PLUGIN_WARNING(                                                     \
                    "%s:%d: Function %s failed with error (%d): %s.\n",         \
                    __FILE__, __LINE__, #call, _status, _error_string);         \
        }                                                                       \
    } while (0)

#endif /* DLB_CUPTI_COMMON_H */
