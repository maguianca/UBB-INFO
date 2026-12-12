package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.RenamePage;

public class RenamePageSteps {

    RenamePage renamePage;

    @Step
    public void rename_to(String newName) {
        renamePage.enter_new_name(newName);
        renamePage.click_rename_confirmation();
    }
}
