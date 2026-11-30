!-------------------------------------------------------------------------------!
!  Copyright 2009-2021 Barcelona Supercomputing Center                          !
!                                                                               !
!  This file is part of the DLB library.                                        !
!                                                                               !
!  DLB is free software: you can redistribute it and/or modify                  !
!  it under the terms of the GNU Lesser General Public License as published by  !
!  the Free Software Foundation, either version 3 of the License, or            !
!  (at your option) any later version.                                          !
!                                                                               !
!  DLB is distributed in the hope that it will be useful,                       !
!  but WITHOUT ANY WARRANTY; without even the implied warranty of               !
!  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                !
!  GNU Lesser General Public License for more details.                          !
!                                                                               !
!  You should have received a copy of the GNU Lesser General Public License     !
!  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                !
!-------------------------------------------------------------------------------!

program test
    use iso_c_binding
    implicit none
    include 'dlbf.h'
    include 'dlbf_drom.h'
    integer :: err, ncpus

    err = DLB_DROM_Attach()
    if (err /= DLB_SUCCESS) error stop "dlb_drom_attach failed"

    ncpus = 0
    err = DLB_DROM_GetNumCpus(ncpus)
    if (err /= DLB_SUCCESS) error stop "dlb_drom_getnumcpus failed"
    if (ncpus <= 0) error stop "dlb_drom_getnumcpus ncpus error"

    err = DLB_DROM_SetProcessMaskStr(0, "0-3", 0)
    if (err /= DLB_ERR_NOPROC) error stop "dlb_drom_setprocessmaskstr failed"

    err = DLB_DROM_Detach()
    if (err /= DLB_SUCCESS) error stop "dlb_drom_detach failed"

end program test
