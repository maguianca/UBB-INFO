package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.RenamePage;

public class RenamePageSteps {

    RenamePage renamePage;

    @Step
    public void enter_new_name(String newName) {
        renamePage.enter_new_name(newName);
    }

    @Step
    public void click_submit() {
        renamePage.click_submit();
    }

    @Step
    public void click_back() {
        renamePage.click_back();
    }

    @Step
    public void rename_file(String newName) {
        enter_new_name(newName);
        click_submit();
        click_back();
    }
}
