package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.CopyPage;

public class CopyPageSteps {

    CopyPage copyPage;

    @Step
    public void enter_destination(String destination) {
        copyPage.enter_destination(destination);
    }

    @Step
    public void click_submit() {
        copyPage.click_submit();
    }

    @Step
    public void click_back() {
        copyPage.click_back();
    }

    @Step
    public void copy_file(String destination) {
        enter_destination(destination);
        click_submit();
        click_back();
    }
}
