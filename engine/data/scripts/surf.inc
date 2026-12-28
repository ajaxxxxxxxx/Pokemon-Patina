EventScript_UseSurf::
	checkpoketool FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, TRUE, EventScript_ToolSurf
	checkfieldmove FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_EndUseSurf
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	lockall
	msgbox gText_WantToUseSurf, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_ReleaseUseSurf
	msgbox gText_PlayerUsedSurf, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_SURF
EventScript_ReleaseUseSurf::
	releaseall
EventScript_EndUseSurf::
	end

EventScript_ToolSurf:
	lockall
	msgbox Text_ToolSurf, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_ReleaseUseSurf
	closemessage
	setfieldeffectargument 0, PARTY_SIZE
	dofieldeffect FLDEFF_USE_SURF
	goto EventScript_ReleaseUseSurf

Text_ToolSurf:
	.string "Launch the surfboard?$"

EventScript_CurrentTooFast::
	lockall
	checkpoketool FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, TRUE, EventScript_ShowFastCurrent
	checkfieldmove FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, FALSE, EventScript_CurrentTooFastEndMsg
EventScript_ShowFastCurrent:
	playse SE_SELECT
	msgbox Text_CurrentTooFast
EventScript_CurrentTooFastEndMsg::
	releaseall
	end
